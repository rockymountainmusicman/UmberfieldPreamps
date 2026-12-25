#pragma once
// Classic Fullerton: the preamps of five Fender-style amps, 1955 to 1965, solved from their circuits. JUCE-free.
// Each is two gain stages with the amp's own tone and volume circuit between them; the big tweed has a cathode follower and its
// tone circuit after that. The output is what each amp sends to its power stage. "Fetzer" puts a J201 JFET on 9 volts in every
// tube socket, biased by the Fetzer Valve's rules, with the same tone circuits around it: an amp in a pedal.
#include "FenderTone.h"

namespace fullerton
{
enum Model { Small57, Wide55, Big58, Black64, Twin65, Models };
enum Kick { KickOff, KickBoost, KickPush };

struct Params
{
    int model = Small57; bool fetzer = false; fendertone::Knobs knobs;
    int kick = KickOff; double kickDb = 10.0, input = 1.0; bool lowJack = false;
};

struct Spec
{
    amp::Device v1, v2; double supply = 250, plate1 = 100.0e3, plate2 = 100.0e3, k1 = 1500, c1 = 25.0e-6, k2 = 1500, c2 = 25.0e-6, follower = 0; double level = 1.0;
};

inline Spec spec (int model, bool fetzer)
{
    // output level: a picked guitar comes out about as loud as it went in, with every amp at its starting knobs (see tests)
    static constexpr double tubeLevel[Models] = { 0.0061, 0.00435, 0.137, 0.0416, 0.0474 }, fetzerLevel[Models] = { 0.246, 0.198, 2.78, 3.56, 5.02 };
    Spec s; s.v1 = s.v2 = amp::tube12AX7();
    switch (model)
    {
        case Small57: s.k2 = 1.0 / (1.0 / 1500.0 + 1.0 / 22000.0); s.c2 = 0.0; break;           // no capacitor on the second cathode; the 22k goes to the speaker
        case Wide55:  s.v1 = amp::tube12AY7(); s.k1 = 1640; s.c1 = 12.5e-6; break;               // half of a shared 820 ohms and 25 uF
        case Big58:   s.v1 = amp::tube12AY7(); s.k1 = 1640; s.c1 = 12.5e-6; s.supply = 280; s.follower = 100.0e3; break;
        case Black64: s.supply = 280; s.k2 = 1640; s.c2 = 12.5e-6; break;
        default:      s.supply = 410; s.k2 = 1640; s.c2 = 12.5e-6; break;
    }
    s.level = tubeLevel[model];
    if (fetzer)
    {
        s.supply = 9.0; s.v1 = s.v2 = amp::fetzerJ201(); s.plate1 = s.plate2 = amp::fetzerDrain (s.v1, s.supply);
        s.k1 = s.k2 = amp::fetzerSource (s.v1); s.c1 = s.c2 = 0.0; if (s.follower > 0) s.follower = 47.0e3; s.level = fetzerLevel[model];
    }
    return s;
}

class Channel
{
public:
    void prepare (double osRate, const Params& p) { dt = 1.0 / osRate; model = p.model; fetzer = p.fetzer; low = p.lowJack; now = p.knobs; rebuild(); settle(); }

    // move the knobs a little towards where they should be; returns true while they are still moving
    void glide (const Params& p, double k)
    {
        bool moved = now.bright != p.knobs.bright; now.bright = p.knobs.bright; low = p.lowJack;
        auto go = [&] (double& at, double to) { const double d = to - at; if (std::abs (d) <= 0.0) return; at = std::abs (d) < 1.0e-4 ? to : at + d * k; moved = true; };
        go (now.volume, p.knobs.volume); go (now.treble, p.knobs.treble); go (now.middle, p.knobs.middle); go (now.bass, p.knobs.bass);
        if (moved) { build(); solve (dt); }
    }

    double process (double x)                               // volts in, output level out
    {
        // both 68k in parallel at jack 1; at jack 2 they halve the signal and act as 34k just the same
        const double g1 = amp::gridVolts (first.dev, low ? 0.5 * x : x, 34.0e3, first.k.volts, ig1);
        a.listen(); const double i1 = first.run (g1, a.openDrive (into2), a.driveOhms());
        const double fb = s.follower > 0 ? tapNow / 4.7e6 : 0.0; double ig = 0.0;
        const double g2 = amp::gridVolts (second().dev, a.openOut (-i1, fb), a.outOhms(), second().k.volts, ig); into2 = fb - ig; a.finish (-i1, into2);
        heat = std::max ({ heat, std::abs (g1) / bias1, std::abs (g2) / bias2 });
        b.listen(); double out;
        if (s.follower > 0)
        {
            pair.run (g2, s.supply, s.plate2, b.openDrive(), b.driveOhms());
            out = b.openOut (pair.i2); tapNow = b.tapVolts (pair.i2, 0.0); b.finish (pair.i2, 0.0);
        }
        else { const double i2 = last.run (g2, b.openDrive(), b.driveOhms()); out = b.openOut (-i2); b.finish (-i2, 0.0); }
        return out * s.level;
    }

    int model = 0; bool fetzer = false; double heat = 0.0;
    struct Idle { double plate1, cathode1, plate2, cathode2, follower; };
    Idle idle() const { return { s.supply - first.i * s.plate1, first.k.volts, s.supply - (s.follower > 0 ? (s.supply - pair.vp) / s.plate2 : last.i) * s.plate2, (s.follower > 0 ? pair.first.k.volts : last.k.volts), pair.vk }; }
    const Spec& parts() const { return s; }

private:
    amp::Stage& second() { return s.follower > 0 ? pair.first : last; }

    void rebuild()
    {
        s = spec (model, fetzer); first = {}; last = {}; pair = {};
        first.dev = s.v1; first.k.set (s.k1, s.c1); second().dev = s.v2; second().k.set (s.k2, s.c2);
        pair.second = s.v2; pair.supply = s.supply; pair.vp = pair.vk = 0.65 * s.supply; into2 = tapNow = 0.0; build();
    }
    void build()
    {
        a.clear(); const int p1 = a.node(); a.supply (p1, s.supply, s.plate1); int g = 0;
        switch (model)
        {
            case Small57: g = fendertone::smallTweed (a, p1, now); break;
            case Wide55:  g = fendertone::wideTweed (a, p1, now); break;
            case Big58:   g = fendertone::bigTweedVolume (a, p1, now); a.R (g, 0, 4.7e6); break;
            default:      g = fendertone::blackface (a, p1, now, model == Twin65); break;
        }
        a.drive = p1; a.out = a.tap = g;
        a.C (g, 0, second().dev.stray + second().dev.miller * (s.v2.jfet ? 6.0 : s.c2 > 0 ? 61.0 : 38.0));      // the tube's own capacitance, grown by its gain

        b.clear(); const int p2 = b.node(); b.drive = p2;
        if (s.follower > 0) { b.R (p2, 0, s.follower); int tap = 0; b.out = fendertone::bigTweedTone (b, p2, now, tap); b.tap = tap; b.C (b.out, 0, 110.0e-12); }
        else
        {
            b.supply (p2, s.supply, s.plate2); const int o = b.node(); b.out = b.tap = o;
            if (model == Small57) { b.C (p2, o, 0.02e-6); b.R (o, 0, 220.0e3); }
            else if (model == Wide55) { b.C (p2, o, 0.02e-6); b.R (o, 0, 1.0e6); }
            else { const int m = b.node(); b.C (p2, m, 0.047e-6); b.R (m, o, 220.0e3); b.R (o, 0, 1.0e6); }
        }
    }
    void solve (double step) { a.solve (step); b.solve (step); first.step (step); second().step (step); }
    void settle()                                           // find where everything idles, then start from there without a thump
    {
        a.startSettling(); b.startSettling(); first.k.startSettling(); second().k.startSettling(); solve (0.0);
        bias1 = bias2 = 1.0; for (int i = 0; i < 40; ++i) process (0.0);
        solve (dt); a.startRunning(); b.startRunning(); first.k.startRunning(); second().k.startRunning();
        bias1 = std::max (0.1, first.k.volts); bias2 = std::max (0.1, second().k.volts); heat = 0.0;
    }

    Spec s; fendertone::Knobs now; bool low = false; double dt = 1.0 / 192000, into2 = 0, ig1 = 0, tapNow = 0, bias1 = 1, bias2 = 1;
    amp::Net a, b; amp::Stage first, last; amp::Follower pair;
};

class Voice                                                 // one channel with its oversampling and its fade between amps
{
public:
    void prepare (double rate, const Params& p)
    {
        sr = rate; times = rate < 50000 ? 4 : rate < 100000 ? 2 : 1; core.prepare (rate * times, p); fade = 1.0; count = 0;
        up1.reset(); up2.reset(); dn1.reset(); dn2.reset(); setGains (p); in = inTo; out = outTo;
    }
    template <class T> void process (T* x, int n, const Params& p)
    {
        setGains (p); const double kg = 1.0 - std::exp (-1.0 / (0.005 * sr)), kk = 1.0 - std::exp (-32.0 / (0.012 * sr)), df = 1.0 / (0.004 * sr);
        for (int i = 0; i < n; ++i)
        {
            const bool change = core.model != p.model || core.fetzer != p.fetzer;
            if (change) { fade -= df; if (fade <= 0.0) { const double h = core.heat; core.prepare (sr * times, p); core.heat = h; fade = 0.0; wait = (int) (0.004 * sr); } }
            else if (wait > 0) --wait; else if (fade < 1.0) fade = std::min (1.0, fade + df);
            if (--count <= 0) { count = 32; if (! change) core.glide (p, kk); }
            in += (inTo - in) * kg; out += (outTo - out) * kg;
            const double v = std::isfinite ((double) x[i]) ? std::clamp ((double) x[i], -16.0, 16.0) * in : 0.0; double y;
            if (times == 1) y = core.process (v);
            else
            {
                double u0, u1; up1.up (v, u0, u1);
                if (times == 2) { u0 = core.process (u0); u1 = core.process (u1); y = dn1.down (u0, u1); }      // in this order: the amp has a memory
                else
                {
                    double q0, q1, q2, q3; up2.up (u0, q0, q1); up2.up (u1, q2, q3);
                    q0 = core.process (q0); q1 = core.process (q1); q2 = core.process (q2); q3 = core.process (q3);
                    const double d0 = dn2.down (q0, q1), d1 = dn2.down (q2, q3); y = dn1.down (d0, d1);
                }
            }
            x[i] = (T) (y * out * fade * fade * (3.0 - 2.0 * fade));
        }
    }
    double takeHeat() { const double h = core.heat; core.heat = 0.0; return h; }
    Channel core;
private:
    void setGains (const Params& p) { const double k = std::pow (10.0, p.kickDb / 20.0); inTo = p.input * (p.kick == KickPush ? k : 1.0); outTo = p.kick == KickBoost ? k : 1.0; }
    double sr = 48000, in = 1, out = 1, inTo = 1, outTo = 1, fade = 1; int times = 4, count = 0, wait = 0;
    amp::Half<10> up1 { 0.03 }, dn1 { 0.03 }; amp::Half<5> up2 { 0.1 }, dn2 { 0.1 };
};

class Engine
{
public:
    void prepare (double rate, const Params& p) { sr = rate; for (auto& v : voice) v.prepare (rate, p); same = true; alike = 0; last = p; }
    void reset() { prepare (sr, last); }
    template <class T> void process (T* const* x, int channels, int n, const Params& p)
    {
        last = p; voice[0].core.heat = voice[1].core.heat = 0.0;
        if (channels > 1)                                   // the same guitar on both sides needs working out only once
        {
            bool equal = true; for (int i = 0; i < n && equal; ++i) equal = ! (x[0][i] < x[1][i] || x[0][i] > x[1][i]);
            if (equal && ! same) { alike += n; if (alike > 3.0 * sr) same = true; }
            if (! equal) { if (same) voice[1] = voice[0]; same = false; alike = 0; }
        }
        voice[0].process (x[0], n, p); heat = voice[0].takeHeat();
        if (channels > 1) { if (same) std::copy (x[0], x[0] + n, x[1]); else { voice[1].process (x[1], n, p); heat = std::max (heat, voice[1].takeHeat()); } }
    }
    double lastHeat() const { return heat; }                // 1 = a grid has been pushed to its limit
    Voice& first() { return voice[0]; }
private:
    std::array<Voice, 2> voice; bool same = true; double alike = 0, sr = 48000, heat = 0; Params last;
};
}
