// IGRIS animation engine: pure C++17, no dependencies.
// Produces self-contained SMIL SVGs (no scripts, no external fonts/images).
#pragma once
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace igris { namespace anim {

struct Theme {
  std::string title_font = "'Segoe UI', 'Helvetica Neue', Arial, sans-serif";
  std::string bg = "#05050A", fg = "#D8D8E8", primary = "#7B5CFF",
              core = "#7FD4FF", accent = "#D1173A",
              font = "'Courier New', Consolas, monospace";
};
struct Options {
  std::string intensity = "medium";  // low | medium | high
  double speed = 1.0;                // 0.25 .. 4
  bool ascii_orbits = true, system_core = true;
};

inline std::string esc(const std::string& s) {
  std::string o;
  for (char c : s) {
    switch (c) {
      case '&': o += "&amp;"; break;
      case '<': o += "&lt;"; break;
      case '>': o += "&gt;"; break;
      case '"': o += "&quot;"; break;
      default: o += c;
    }
  }
  return o;
}
inline std::string f(double v) { std::ostringstream o; o << std::fixed << std::setprecision(1) << v; return o.str(); }
inline std::string f2(double v) { std::ostringstream o; o << std::fixed << std::setprecision(3) << v; return o.str(); }
struct Rng {
  unsigned s; explicit Rng(unsigned x) : s(x) {}
  double next() { s = s * 1664525u + 1013904223u; return (s >> 8) / 16777216.0; }
};
inline int level(const std::string& i) { return i == "low" ? 0 : (i == "high" ? 2 : 1); }
inline double clampSpeed(double s) { return s < 0.25 ? 0.25 : (s > 4.0 ? 4.0 : s); }
constexpr double PI = 3.14159265358979323846;

inline std::string head(int w, int h, const std::string& label) {
  std::ostringstream s;
  s << "<svg xmlns=\"http://www.w3.org/2000/svg\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" "
    << "viewBox=\"0 0 " << w << " " << h << "\" width=\"" << w << "\" height=\"" << h
    << "\" role=\"img\" aria-label=\"" << esc(label) << "\">\n";
  return s.str();
}
inline std::string blur_filter(const std::string& id, double sd) {
  return "<filter id=\"" + id + "\" x=\"-60%\" y=\"-60%\" width=\"220%\" height=\"220%\"><feGaussianBlur stdDeviation=\"" + f(sd) + "\"/></filter>\n";
}
// eased 3-key pulse (a -> b -> a) so motion has no hard turnarounds
inline std::string pulse(const std::string& attr, const std::string& vals, double dur) {
  return "<animate attributeName=\"" + attr + "\" values=\"" + vals + "\" keyTimes=\"0;0.5;1\" calcMode=\"spline\" "
         "keySplines=\"0.45 0 0.55 1;0.45 0 0.55 1\" dur=\"" + f(dur) + "s\" repeatCount=\"indefinite\"/>";
}
inline std::string spin(double cx, double cy, double dur, bool rev = false) {
  std::ostringstream s;
  s << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"" << (rev ? 360 : 0) << " " << f(cx) << " " << f(cy)
    << "\" to=\"" << (rev ? 0 : 360) << " " << f(cx) << " " << f(cy) << "\" dur=\"" << f(dur) << "s\" repeatCount=\"indefinite\"/>";
  return s.str();
}

// ---------- IGRIS core: lit ASCII orbit swarm ----------
inline std::string orbits_svg(const Theme& t, const Options& o) {
  const double cx = 400, cy = 225;
  int L = level(o.intensity);
  int N = L == 0 ? 4 : (L == 1 ? 6 : 9);
  int P = L == 0 ? 6 : (L == 1 ? 9 : 11);
  int trails = L == 0 ? 1 : 2;
  double sp = clampSpeed(o.speed);
  std::ostringstream s;
  s << head(800, 450, "IGRIS core with ASCII orbit swarm");
  s << "<defs>\n"
    << "<radialGradient id=\"glow\"><stop offset=\"0\" stop-color=\"#FFFFFF\"/><stop offset=\"0.25\" stop-color=\"" << t.core
    << "\" stop-opacity=\"0.85\"/><stop offset=\"1\" stop-color=\"" << t.primary << "\" stop-opacity=\"0\"/></radialGradient>\n"
    << "<radialGradient id=\"bgv\" cx=\"0.5\" cy=\"0.5\" r=\"0.7\"><stop offset=\"0\" stop-color=\"" << t.primary
    << "\" stop-opacity=\"0.20\"/><stop offset=\"1\" stop-color=\"" << t.bg << "\" stop-opacity=\"0\"/></radialGradient>\n"
    << "<radialGradient id=\"ray\" gradientUnits=\"userSpaceOnUse\" cx=\"400\" cy=\"225\" r=\"205\"><stop offset=\"0\" stop-color=\"" << t.core
    << "\" stop-opacity=\"0.55\"/><stop offset=\"1\" stop-color=\"" << t.core << "\" stop-opacity=\"0\"/></radialGradient>\n"
    << "<linearGradient id=\"flareH\"><stop offset=\"0\" stop-color=\"" << t.core << "\" stop-opacity=\"0\"/><stop offset=\"0.5\" stop-color=\"#FFFFFF\"/>"
    << "<stop offset=\"1\" stop-color=\"" << t.core << "\" stop-opacity=\"0\"/></linearGradient>\n"
    << blur_filter("b2", 1.6) << blur_filter("b4", 4) << blur_filter("b6", 6) << blur_filter("b14", 14) << blur_filter("b30", 30)
    << "<clipPath id=\"disc\"><circle cx=\"400\" cy=\"225\" r=\"200\"/></clipPath>\n</defs>\n";
  s << "<rect width=\"800\" height=\"450\" rx=\"10\" fill=\"" << t.bg << "\"/>\n<rect width=\"800\" height=\"450\" rx=\"10\" fill=\"url(#bgv)\"/>\n";

  // star dust (static, a few twinkle)
  Rng rg(1221);
  for (int i = 0; i < 44; ++i) {
    double x = rg.next() * 800, y = rg.next() * 450, r = 0.5 + rg.next() * 0.7, op = 0.2 + rg.next() * 0.4;
    s << "<circle cx=\"" << f(x) << "\" cy=\"" << f(y) << "\" r=\"" << f(r) << "\" fill=\"" << t.fg << "\" opacity=\"" << f(op) << "\">";
    if (i % 5 == 0) s << pulse("opacity", f(op) + ";" + f(op * 0.2) + ";" + f(op), (3 + rg.next() * 4) / sp);
    s << "</circle>\n";
  }

  // frame: thin ring + soft-glow rotating arcs
  auto arc = [&](const std::string& col, int dash, double dur, bool rev, double w) {
    std::ostringstream a;
    a << "<circle cx=\"400\" cy=\"225\" r=\"205\" fill=\"none\" stroke=\"" << col << "\" stroke-width=\"" << f(w) << "\" stroke-dasharray=\"" << dash
      << " " << (1288 - dash) << "\" stroke-linecap=\"round\">" << spin(cx, cy, dur / sp, rev) << "</circle>\n";
    return a.str();
  };
  s << "<circle cx=\"400\" cy=\"225\" r=\"205\" fill=\"none\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.5\" stroke-width=\"1.5\"/>\n"
    << "<circle cx=\"400\" cy=\"225\" r=\"212\" fill=\"none\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.3\" stroke-dasharray=\"2 8\">" << spin(cx, cy, 90 / sp) << "</circle>\n"
    << "<g filter=\"url(#b6)\" opacity=\"0.8\">" << arc(t.core, 70, 26, false, 5) << arc(t.accent, 36, 38, true, 5) << "</g>\n"
    << arc(t.core, 70, 26, false, 3) << arc(t.accent, 36, 38, true, 3);

  if (o.system_core) {
    // volumetric light rays (soft, additive)
    s << "<g style=\"mix-blend-mode:screen\" opacity=\"0.35\" filter=\"url(#b4)\">" << "<g>" << spin(cx, cy, 120 / sp);
    for (int i = 0; i < 9; ++i) {
      double a = 2 * PI * i / 9 + 0.3, w = 0.05 + 0.03 * (i % 3);
      s << "<polygon points=\"400,225 " << f(cx + 205 * std::cos(a - w)) << "," << f(cy + 205 * std::sin(a - w)) << " "
        << f(cx + 205 * std::cos(a + w)) << "," << f(cy + 205 * std::sin(a + w)) << "\" fill=\"url(#ray)\"/>";
    }
    s << "</g></g>\n";
    // scan line
    s << "<g clip-path=\"url(#disc)\"><rect x=\"200\" y=\"25\" width=\"400\" height=\"2\" fill=\"" << t.core << "\" opacity=\"0.3\">"
      << "<animateTransform attributeName=\"transform\" type=\"translate\" values=\"0 0;0 400\" dur=\"" << f(7 / sp) << "s\" repeatCount=\"indefinite\"/></rect></g>\n";
    // layered bloom
    s << "<circle cx=\"400\" cy=\"225\" r=\"140\" fill=\"" << t.primary << "\" opacity=\"0.2\" filter=\"url(#b30)\">" << pulse("r", "125;152;125", 5 / sp) << "</circle>\n"
      << "<circle cx=\"400\" cy=\"225\" r=\"64\" fill=\"" << t.core << "\" opacity=\"0.4\" filter=\"url(#b14)\">" << pulse("r", "56;74;56", 4 / sp) << "</circle>\n"
      << "<circle cx=\"400\" cy=\"225\" r=\"70\" fill=\"url(#glow)\">" << pulse("r", "60;80;60", 4 / sp) << "</circle>\n";
    auto poly = [&](int n, double r, double rot) {
      std::ostringstream p;
      for (int i = 0; i < n; ++i) { double a = rot + 2 * PI * i / n; p << f(cx + r * std::cos(a)) << "," << f(cy + r * std::sin(a)) << " "; }
      return p.str();
    };
    s << "<g fill=\"none\" stroke-width=\"1\">\n"
      << "<polygon points=\"" << poly(6, 40, 0) << "\" stroke=\"" << t.primary << "\">" << spin(cx, cy, 20 / sp) << "</polygon>\n"
      << "<polygon points=\"" << poly(3, 27, -PI / 2) << "\" stroke=\"" << t.accent << "\">" << spin(cx, cy, 14 / sp, true) << "</polygon>\n"
      << "<polygon points=\"" << poly(4, 56, PI / 4) << "\" stroke=\"" << t.core << "\" stroke-opacity=\"0.5\" stroke-dasharray=\"4 6\">" << spin(cx, cy, 34 / sp) << "</polygon>\n</g>\n";
  }

  if (o.ascii_orbits) {
    const char* heads = "+*#=";
    const std::string palette[3] = {t.core, t.primary, t.fg};
    for (int i = 0; i < N; ++i) {
      double rx = 70 + (N > 1 ? i * (125.0 / (N - 1)) : 0), ry = rx * (0.28 + 0.07 * (i % 4));
      double th = (180.0 * i / N) + 12, a = th * PI / 180;
      double x1 = cx - rx * std::cos(a), y1 = cy - rx * std::sin(a), x2 = cx + rx * std::cos(a), y2 = cy + rx * std::sin(a);
      int sweep = i % 2;
      std::ostringstream path;
      path << "M" << f(x1) << "," << f(y1) << " A" << f(rx) << "," << f(ry) << " " << f(th) << " 1," << sweep << " " << f(x2) << "," << f(y2)
           << " A" << f(rx) << "," << f(ry) << " " << f(th) << " 1," << sweep << " " << f(x1) << "," << f(y1) << "Z";
      bool crimson = (i % 4 == 3);
      const std::string& col = crimson ? t.accent : palette[i % 3];
      {
        double hh = (rx - ry) * (rx - ry) / ((rx + ry) * (rx + ry));
        double per = PI * (rx + ry) * (1 + 3 * hh / (10 + std::sqrt(4 - 3 * hh)));
        int cnt = int(per / 8.6) + 2;
        std::string dashes;
        for (int c = 0; c < cnt; ++c) dashes += (c % 5 == 4) ? ":" : "-";
        s << "<path id=\"o" << i << "\" d=\"" << path.str() << "\" fill=\"none\"/>\n"
          << "<text font-size=\"9\" letter-spacing=\"3.2\" fill=\"" << col << "\" opacity=\"0.32\" font-family=\"" << esc(t.font)
          << "\"><textPath href=\"#o" << i << "\" xlink:href=\"#o" << i << "\">" << dashes << "</textPath></text>\n";
      }
      double dur = (9 + rx / 9.0) / sp, fs = 11 + (i % 3);
      for (int j = 0; j < P; ++j) {
        double ph = dur * (double(j) / P);
        for (int k = 0; k <= trails; ++k) {
          double lag = k * dur * 0.018;
          std::string ch = k == 0 ? std::string(1, heads[(i + j) % 4]) : (k == 1 ? ":" : ".");
          double op = k == 0 ? 0.95 : (k == 1 ? 0.55 : 0.3);
          s << "<text font-size=\"" << f(fs) << "\" fill=\"" << col << "\" opacity=\"" << f(op)
            << "\" text-anchor=\"middle\" dominant-baseline=\"central\" font-family=\"" << esc(t.font) << "\">"
            << "<animateMotion dur=\"" << f(dur) << "s\" begin=\"" << f(-ph + lag) << "s\" repeatCount=\"indefinite\" path=\"" << path.str() << "\"/>";
          if (k == 0) {  // depth cue: near side of the orbit is larger and brighter, far side smaller and dim
            s << "<animate attributeName=\"opacity\" values=\"0.7;1;0.7;0.28;0.7\" keyTimes=\"0;0.25;0.5;0.75;1\" dur=\"" << f(dur) << "s\" begin=\""
              << f(-ph) << "s\" repeatCount=\"indefinite\"/><animate attributeName=\"font-size\" values=\"" << f(fs) << ";" << f(fs * 1.3) << ";" << f(fs) << ";"
              << f(fs * 0.75) << ";" << f(fs) << "\" keyTimes=\"0;0.25;0.5;0.75;1\" dur=\"" << f(dur) << "s\" begin=\"" << f(-ph) << "s\" repeatCount=\"indefinite\"/>";
          }
          s << esc(ch) << "</text>\n";
        }
      }
    }
  }
  if (o.system_core) {
    // anamorphic streak + lens ghosts
    s << "<g style=\"mix-blend-mode:screen\">"
      << "<ellipse cx=\"400\" cy=\"225\" rx=\"310\" ry=\"3\" fill=\"" << t.core << "\" opacity=\"0.5\" filter=\"url(#b2)\">" << pulse("opacity", "0.35;0.7;0.35", 4 / sp) << "</ellipse>\n"
      << "<rect x=\"180\" y=\"224.4\" width=\"440\" height=\"1.2\" fill=\"url(#flareH)\" opacity=\"0.9\"/>\n"
      << "<rect x=\"399.4\" y=\"35\" width=\"1.2\" height=\"380\" fill=\"" << t.core << "\" opacity=\"0.35\"/>\n"
      << "<circle cx=\"318\" cy=\"225\" r=\"15\" fill=\"none\" stroke=\"" << t.accent << "\" stroke-opacity=\"0.35\"/>\n"
      << "<circle cx=\"478\" cy=\"225\" r=\"9\" fill=\"" << t.primary << "\" opacity=\"0.25\" filter=\"url(#b2)\"/>\n"
      << "<circle cx=\"530\" cy=\"225\" r=\"26\" fill=\"none\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.25\"/>\n</g>\n"
      << "<circle cx=\"400\" cy=\"225\" r=\"9\" fill=\"#FFFFFF\" filter=\"url(#b2)\">" << pulse("opacity", "0.75;1;0.75", 2 / sp) << "</circle>\n";
  }
  s << "</svg>\n";
  return s.str();
}

}}  // namespace igris::anim
