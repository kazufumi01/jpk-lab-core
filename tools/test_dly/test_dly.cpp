#include "DelayCore.h"
#include <cstdio>
#include <random>
using namespace jpk::dly;
static int fails = 0;
#define CHECK(c, m) do { bool ok_ = (c); std::printf("  %-62s %s\n", m, ok_ ? "OK" : "FAIL"); if (! ok_) ++fails; } while (0)
int main()
{
    { Core c (48000); Params p; p.mix = 0; c.setParams (p, true); std::mt19937 g (1); std::uniform_real_distribution<float> d (-1, 1);
      std::vector<float> l (4800), r (4800), l0, r0; for (auto& x : l) x = d (g); for (auto& x : r) x = d (g); l0 = l; r0 = r; c.process (l.data(), r.data(), 4800);
      CHECK (l == l0 && r == r0, "mix 0 is bit-exact"); }
    { Params p; p.timeMs = 652; p.fb = 0.3; auto a = analyse (p);
      std::printf ("  fb 0.3: repeats %d, first %.0f ms, levels %.1f %.1f %.1f\n", a.repeats, a.firstMs, a.echoDb[0], a.echoDb[1], a.echoDb[2]);
      CHECK (a.repeats == 3 || a.repeats == 4, "fb 0.3 gives 3-4 repeats within 30 dB");
      CHECK (std::abs (a.echoDb[1] - 20.0 * std::log10 (0.3)) < 0.5, "second repeat is fb below the first"); }
    { Params p; p.timeMs = 500; p.fb = 0.7; auto a = analyse (p); CHECK (a.repeats >= 8 && a.repeats <= 12, "fb 0.7 gives about 10 repeats"); }
    { Params p; p.timeMs = 489; p.fb = 0.25; auto b = analyse (p); Params q = p; q.lowHz = 300; auto lo = analyse (q); q = p; q.highHz = 3000; auto hi = analyse (q);
      std::printf ("  cuts: low %.1f->%.1f high %.1f->%.1f\n", b.lowDb, lo.lowDb, b.highDb, hi.highDb);
      CHECK (lo.lowDb < -5 && hi.highDb < -5 && std::abs (b.lowDb) < 0.01, "low/high cut reduce the band share of the repeats"); }
    { Core c (48000); Params p; p.mix = 1; p.timeMs = 300; p.fb = 0.9; c.setParams (p, true); int n = 48000 * 4; std::vector<float> in (n, 0), zl (n), zr (n); in[0] = 1;
      std::mt19937 g (2); std::uniform_real_distribution<float> d (-0.1f, 0.1f); for (int i = 1; i < n; i += 97) in[i] = d (g);
      float peak = 0; bool fin = true;
      for (int pos = 0; pos < n; pos += 480) { Params q = p; q.timeMs = (pos / 480) % 40 < 20 ? 300 : 650; c.setParams (q); c.processWet (in.data() + pos, in.data() + pos, zl.data() + pos, zr.data() + pos, std::min (480, n - pos)); }
      for (float x : zl) { fin &= std::isfinite (x); peak = std::max (peak, std::abs (x)); }
      std::printf ("  peak with time jumps and fb 0.9: %.2f\n", peak); CHECK (fin && peak < 3.0f, "time changes stay finite and bounded"); }
    { Core c (44100); Params p; p.mix = 1; p.timeMs = 3000; c.setParams (p, true); std::vector<float> in (44100 * 4, 0), z (44100 * 4), z2 (44100 * 4); in[0] = 1; c.processWet (in.data(), in.data(), z.data(), z2.data(), (int) in.size());
      CHECK (std::abs (z[(size_t) (44100 * 3)]) > 0.9f, "3 s delay at 44.1 kHz lands at 3 s"); }
    std::printf (fails ? "%d FAILED\n" : "ALL OK\n", fails); return fails ? 1 : 0;
}
