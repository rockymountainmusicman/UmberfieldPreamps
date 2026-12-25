#pragma once
// AmpCore: the parts every Umberfield amp preamp is made of. JUCE-free.
//   Net       a network of resistors and capacitors, solved from the schematic (nodal analysis, trapezoidal rule)
//   Device    a triode (Koren's equation) or a JFET (the "Fetzer Valve")
//   Stage     a tube with its cathode resistor and capacitor, solved together with the network on its plate
//   Follower  a stage wired straight into a cathode follower
//   Half      halfband filters for running all of it at a higher rate
#include <algorithm>
#include <array>
#include <cmath>

namespace amp
{
constexpr double pi = 3.14159265358979323846;
inline double audioTaper (double x) { return (std::pow (81.0, std::clamp (x, 0.0, 1.0)) - 1.0) / 80.0; }
inline double softplus (double x) { return x > 30.0 ? x : x < -30.0 ? 0.0 : std::log1p (std::exp (x)); }
inline double sigmoid (double x) { return x > 30.0 ? 1.0 : x < -30.0 ? 0.0 : 1.0 / (1.0 + std::exp (-x)); }

//==============================================================================
// Node 0 is ground. "drive" is where a tube's plate (or cathode) puts its current, "out" is where the next grid listens.
class Net
{
public:
    static constexpr int MaxNodes = 11, MaxCaps = 9;

    void clear() { n = 1; caps = 0; for (auto& r : g) r.fill (0.0); feed.fill (0.0); drive = out = tap = 1; }
    int node() { return n++; }
    void R (int a, int b, double ohms) { stamp (g, a, b, 1.0 / std::max (ohms, 1.0)); }
    void C (int a, int b, double farads) { ca[(size_t) caps] = a; cb[(size_t) caps] = b; cf[(size_t) caps++] = farads; }
    void pot (int top, int wiper, int bottom, double ohms, double pos) { R (top, wiper, ohms * (1.0 - pos) + 20.0); R (wiper, bottom, ohms * pos + 20.0); }
    void supply (int a, double volts, double ohms) { R (a, 0, ohms); feed[(size_t) a] += volts / ohms; }   // a plate resistor up to B+

    // Work out the matrix for this step length. dt = 0 gives the idle (DC) solution, with every capacitor open.
    void solve (double dt)
    {
        Mat m = g; dc = dt <= 0.0;
        for (int k = 0; k < caps; ++k) { const double was = gc[(size_t) k]; gc[(size_t) k] = dc ? 1.0e-13 : 2.0 * cf[(size_t) k] / dt; if (! dc && was > 0.0) hist[(size_t) k] *= gc[(size_t) k] / was; stamp (m, ca[(size_t) k], cb[(size_t) k], gc[(size_t) k]); }
        for (int i = 1; i < n; ++i) m[(size_t) i][(size_t) i] += 1.0e-13;
        Mat inv {}; invert (m, inv);
        auto z = [&inv] (int a, int b) { return a == 0 || b == 0 ? 0.0 : inv[(size_t) a][(size_t) b]; };
        const int ports[3] = { drive, out, tap };
        for (int p = 0; p < 3; ++p)
        {
            for (int k = 0; k < caps; ++k) portCap[(size_t) p][(size_t) k] = z (ports[p], ca[(size_t) k]) - z (ports[p], cb[(size_t) k]);
            portDc[(size_t) p] = 0.0; for (int j = 1; j < n; ++j) portDc[(size_t) p] += z (ports[p], j) * feed[(size_t) j];
            for (int q = 0; q < 2; ++q) portZ[(size_t) p][(size_t) q] = z (ports[p], ports[q]);
        }
        for (int c = 0; c < caps; ++c)
        {
            const int a = ca[(size_t) c], b = cb[(size_t) c];
            for (int k = 0; k < caps; ++k) capCap[(size_t) c][(size_t) k] = z (a, ca[(size_t) k]) - z (a, cb[(size_t) k]) - z (b, ca[(size_t) k]) + z (b, cb[(size_t) k]);
            capDc[(size_t) c] = 0.0; for (int j = 1; j < n; ++j) capDc[(size_t) c] += (z (a, j) - z (b, j)) * feed[(size_t) j];
            for (int q = 0; q < 2; ++q) capZ[(size_t) c][(size_t) q] = z (a, ports[q]) - z (b, ports[q]);
        }
    }

    // One sample: listen() finds what the ports would do with no current pushed in, finish() takes the real currents and moves on.
    void listen() { for (int p = 0; p < 3; ++p) { double v = portDc[(size_t) p]; for (int k = 0; k < caps; ++k) v += portCap[(size_t) p][(size_t) k] * hist[(size_t) k]; open[(size_t) p] = v; } }
    double openDrive (double iOut = 0.0) const { return open[0] + portZ[0][1] * iOut; }
    double openOut (double iDrive, double iOut = 0.0) const { return open[1] + portZ[1][0] * iDrive + portZ[1][1] * iOut; }
    double driveOhms() const { return portZ[0][0]; }
    double outOhms() const { return portZ[1][1]; }
    double tapVolts (double iDrive, double iOut) const { return open[2] + portZ[2][0] * iDrive + portZ[2][1] * iOut; }
    void finish (double iDrive, double iOut)                // currents INTO the nodes
    {
        std::array<double, MaxCaps> v;
        for (int c = 0; c < caps; ++c)
        {
            double x = capDc[(size_t) c] + capZ[(size_t) c][0] * iDrive + capZ[(size_t) c][1] * iOut;
            for (int k = 0; k < caps; ++k) x += capCap[(size_t) c][(size_t) k] * hist[(size_t) k];
            v[(size_t) c] = x;
        }
        for (int c = 0; c < caps; ++c) if (dc) idle[(size_t) c] = v[(size_t) c]; else hist[(size_t) c] = 2.0 * gc[(size_t) c] * v[(size_t) c] - hist[(size_t) c];
    }
    void startSettling() { hist.fill (0.0); }
    void startRunning() { for (int c = 0; c < caps; ++c) hist[(size_t) c] = gc[(size_t) c] * idle[(size_t) c]; }   // call after solve (dt)

    int drive = 1, out = 1, tap = 1;

private:
    using Mat = std::array<std::array<double, MaxNodes>, MaxNodes>;
    static void stamp (Mat& m, int a, int b, double y)
    {
        if (a) m[(size_t) a][(size_t) a] += y;
        if (b) m[(size_t) b][(size_t) b] += y;
        if (a && b) { m[(size_t) a][(size_t) b] -= y; m[(size_t) b][(size_t) a] -= y; }
    }
    void invert (Mat& m, Mat& inv) const                    // Gauss-Jordan; a passive network is always well behaved on the diagonal
    {
        for (int i = 1; i < n; ++i) inv[(size_t) i][(size_t) i] = 1.0;
        for (int i = 1; i < n; ++i)
        {
            const double d = 1.0 / m[(size_t) i][(size_t) i];
            for (int j = 1; j < n; ++j) { m[(size_t) i][(size_t) j] *= d; inv[(size_t) i][(size_t) j] *= d; }
            for (int r = 1; r < n; ++r) if (r != i) { const double f = m[(size_t) r][(size_t) i]; if (std::abs (f) > 0.0) for (int j = 1; j < n; ++j) { m[(size_t) r][(size_t) j] -= f * m[(size_t) i][(size_t) j]; inv[(size_t) r][(size_t) j] -= f * inv[(size_t) i][(size_t) j]; } }
        }
    }

    int n = 1, caps = 0; bool dc = false;
    Mat g {}; std::array<double, MaxNodes> feed {};
    std::array<int, MaxCaps> ca {}, cb {};
    std::array<double, MaxCaps> cf {}, gc {}, hist {}, idle {}, capDc {};
    std::array<std::array<double, MaxCaps>, MaxCaps> capCap {};
    std::array<std::array<double, 2>, MaxCaps> capZ {};
    std::array<std::array<double, MaxCaps>, 3> portCap {};
    std::array<std::array<double, 2>, 3> portZ {};
    std::array<double, 3> portDc {}, open {};
};

//==============================================================================
struct Flow { double i, dp, dg; };                          // current, and its slope with plate and with grid voltage

struct Device
{
    bool jfet = false;
    double mu = 100.0, kg = 657.962, kp = 679.774, kvb = 25690.8;       // Koren's triode, exponent 1.5
    double vp = 0.75, idss = 0.35e-3;                                    // JFET: pinch-off volts and full current
    double miller = 1.7e-12, stray = 1.6e-12 + 6.0e-12;                  // grid to plate, and grid to everything else

    Flow plate (double vpk, double vgk) const
    {
        if (vpk <= 0.0) return { 0.0, 1.0e-9, 0.0 };
        if (jfet)
        {
            const double u = vgk + vp, k = idss / (vp * vp);
            if (u <= 0.0) return { 0.0, 1.0e-9, 0.0 };
            if (vpk >= u) return { k * u * u, 1.0e-9, 2.0 * k * u };
            return { k * (2.0 * u - vpk) * vpk, 2.0 * k * (u - vpk) + 1.0e-9, 2.0 * k * vpk };
        }
        const double r2 = 1.0 / (kvb + vpk * vpk), r = std::sqrt (r2), a = kp * (1.0 / mu + vgk * r);
        double sp, sg; if (a > 30.0) { sp = a; sg = 1.0; } else if (a < -30.0) return { 0.0, 1.0e-9, 0.0 }; else { const double e = std::exp (a); sp = std::log1p (e); sg = e / (1.0 + e); }
        const double E = vpk / kp * sp, q = std::sqrt (E) / kg;
        return { E * q, 1.5 * q * std::max (0.0, sp / kp - sg * vgk * vpk * vpk * r * r2) + 1.0e-9, 1.5 * q * vpk * sg * r };
    }
    // current into the grid once it goes positive (triode: Dempwolf and Zoelzer's measured 12AX7), or through the JFET's gate junction
    Flow grid (double vgk) const
    {
        if (jfet) { const double c = 22.0, G = 1.0 / 150.0, x = c * (vgk - 0.55); return { G * softplus (x) / c, 0.0, G * sigmoid (x) }; }
        constexpr double c = 9.901, G = 6.177e-4, xi = 1.314; const double x = c * vgk; if (x < -30.0) return { 0.0, 0.0, 0.0 };
        const double s = std::max (softplus (x) / c, 1.0e-15), p = std::pow (s, xi - 1.0); return { G * s * p, 0.0, G * xi * p * sigmoid (x) };
    }
};
inline Device tube12AX7() { return {}; }
inline Device tube12AY7() { Device d; d.mu = 44.0; d.kg = 950.56; d.kp = 190.465; d.kvb = 300.0; d.miller = 1.3e-12; d.stray = 1.3e-12 + 6.0e-12; return d; }
inline Device fetzerJ201() { Device d; d.jfet = true; d.miller = 1.3e-12; d.stray = 10.0e-12; return d; }
// the Fetzer Valve's two rules: source and drain resistor from the JFET's own pinch-off and current
inline double fetzerSource (const Device& d) { return 0.83 * d.vp / d.idss; }
inline double fetzerDrain (const Device& d, double supply) { return 0.9 * (supply - 2.0 * d.vp) / d.idss; }

// what a grid really gets from its source once it starts drawing current
inline double gridVolts (const Device& d, double open, double ohms, double cathode, double& current)
{
    current = 0.0; if (open - cathode < -0.7) return open;
    double v = std::min (open, cathode + (d.jfet ? 0.6 : 0.3));
    for (int i = 0; i < 12; ++i)
    {
        const auto f = d.grid (v - cathode); const double e = v + ohms * f.i - open, step = e / (1.0 + ohms * f.dg);
        v -= std::clamp (step, -2.0, 2.0); if (std::abs (step) < 1.0e-6) break;
    }
    current = (open - v) / ohms; return v;
}

//==============================================================================
class Cathode                                               // the resistor under a tube, and the capacitor across it
{
public:
    void set (double r, double c) { ohms = r; farads = c; }
    void step (double dt) { if (dt <= 0.0 || farads <= 0.0) { z = ohms; gc = 0.0; } else { gc = 2.0 * farads / dt; z = 1.0 / (1.0 / ohms + gc); } }
    double open() const { return z * hist; }
    double impedance() const { return z; }
    double volts = 0.0;
    void finish (double i) { volts = z * (hist + i); if (gc > 0.0) hist = 2.0 * gc * volts - hist; }
    void startSettling() { hist = 0.0; }
    void startRunning() { hist = gc * volts; }
private:
    double ohms = 1500, farads = 0, z = 1500, gc = 0, hist = 0;
};

struct Stage
{
    Device dev; Cathode k; double i = 0.0, before = 0.0;
    void step (double dt) { k.step (dt); }
    // plate current for this grid voltage, with "open" volts behind "ohms" at the plate
    double run (double vg, double open, double ohms)
    {
        const double k0 = k.open(), zk = k.impedance(), most = std::max (0.0, (open - k0) / (ohms + zk));
        double x = std::clamp (2.0 * i - before, 0.0, most), lo = 0.0, hi = most; before = i;    // start from where it was heading
        for (int n = 0; n < 24; ++n)
        {
            const auto f = dev.plate (open - k0 - (ohms + zk) * x, vg - k0 - zk * x);
            const double e = f.i - x; (e > 0.0 ? lo : hi) = x;
            double next = x + e / (1.0 + f.dp * (ohms + zk) + f.dg * zk);
            if (next < lo || next > hi) next = 0.5 * (lo + hi);
            const double moved = std::abs (next - x); x = next; if (moved * ohms < (dev.jfet ? 2.0e-4 : 5.0e-3)) break;     // each round squares the error, so what is left is far smaller
        }
        i = x; k.finish (x); return x;
    }
};

// A gain stage whose plate feeds a cathode follower's grid directly, as in the big tweeds. The follower's grid draws current on
// loud notes and leans on the first plate: that gentle squash is part of the sound, so the two are solved as one.
struct Follower
{
    Stage first; Device second; double supply = 280.0, i2 = 0.0, ig = 0.0, vp = 180.0, vk = 180.0;
    // plate side: "openP" behind "ohmsP". Follower cathode: "openK" behind "ohmsK", taking current in.
    void run (double vg, double openP, double ohmsP, double openK, double ohmsK)
    {
        const double k0 = first.k.open(), zk = first.k.impedance(); double i1 = first.i;
        for (int n = 0; n < 30; ++n)
        {
            // first tube, linear around where it is now
            const auto a = first.dev.plate (vp - k0 - zk * i1, vg - k0 - zk * i1); const double den = 1.0 + zk * (a.dp + a.dg);
            const double Ia = i1 + (a.i - i1) / den, Ga = a.dp / den;
            const auto b = second.plate (supply - vk, vp - vk); const auto g = second.grid (vp - vk);
            const double e1 = (vp - openP) / ohmsP + Ia + g.i, e2 = (vk - openK) / ohmsK - b.i - g.i;
            const double a11 = 1.0 / ohmsP + Ga + g.dg, a12 = -g.dg, a21 = -b.dg - g.dg, a22 = 1.0 / ohmsK + b.dp + b.dg + g.dg, det = a11 * a22 - a12 * a21;
            const double lim = second.jfet ? 0.5 : 12.0;
            const double dvp = std::clamp ((a22 * e1 - a12 * e2) / det, -lim, lim), dvk = std::clamp ((a11 * e2 - a21 * e1) / det, -lim, lim);
            vp -= dvp; vk -= dvk; i1 = std::max (0.0, Ia - Ga * dvp); i2 = b.i; ig = g.i;
            if (std::abs (dvp) + std::abs (dvk) < (second.jfet ? 1.0e-4 : 2.0e-3)) break;
        }
        i2 = (vk - openK) / ohmsK; first.i = i1; first.k.finish (i1);        // i2 now includes the grid current arriving at the cathode
    }
};

//==============================================================================
// Halfband made of two chains of allpass filters: steep, cheap, and no delay worth reporting. Even and odd coefficients alternate.
template <int N> class Half
{
public:
    explicit Half (double transition)                       // elliptic halfband design (Valenzuela and Constantinides)
    {
        double k = std::tan ((1.0 - transition * 2.0) * pi / 4.0); k *= k;
        const double kk = std::pow (1.0 - k * k, 0.25), e = 0.5 * (1.0 - kk) / (1.0 + kk), e4 = e * e * e * e, q = e * (1.0 + e4 * (2.0 + e4 * (15.0 + 150.0 * e4)));
        const int order = 2 * N + 1;
        for (int c = 1; c <= N; ++c)
        {
            double num = 0.0, den = 0.5;
            for (int i = 0; i < 12; ++i) num += (i % 2 ? -1.0 : 1.0) * std::pow (q, i * (i + 1)) * std::sin ((2 * i + 1) * c * pi / order);
            for (int i = 1; i < 12; ++i) den += (i % 2 ? -1.0 : 1.0) * std::pow (q, i * i) * std::cos (2 * i * c * pi / order);
            const double ww = std::pow (num * std::pow (q, 0.25) / den, 2.0), t = std::sqrt ((1.0 - ww * k) * (1.0 - ww / k)) / (1.0 + ww);
            coef[(size_t) (c - 1)] = (1.0 - t) / (1.0 + t);
        }
    }
    void reset() { x.fill (0.0); y.fill (0.0); }
    void up (double in, double& a, double& b) { a = chain (in, 0); b = chain (in, 1); }
    double down (double a, double b) { return 0.5 * (chain (b, 0) + chain (a, 1)); }
private:
    double chain (double v, int from) { for (int i = from; i < N; i += 2) { const auto s = (size_t) i; const double o = coef[s] * (v - y[s]) + x[s]; x[s] = v; y[s] = o; v = o; } return v; }
    std::array<double, (size_t) N> coef {}, x {}, y {};
};
}
