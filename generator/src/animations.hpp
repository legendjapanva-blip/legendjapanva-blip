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
  bool ascii_orbits = true, shadow_swarm = true, system_core = true, boot_log = true;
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
inline std::string f(double v) {
  std::ostringstream o; o << std::fixed << std::setprecision(1) << v; return o.str();
}
inline std::string f2(double v) {
  std::ostringstream o; o << std::fixed << std::setprecision(3) << v; return o.str();
}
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

// ---------- A + C: IGRIS core with ASCII orbit swarm ----------
inline std::string orbits_svg(const Theme& t, const Options& o) {
  const double cx = 400, cy = 225;
  int L = level(o.intensity);
  int N = L == 0 ? 4 : (L == 1 ? 6 : 9);   // orbits
  int P = L == 0 ? 6 : (L == 1 ? 9 : 11);   // particles per orbit
  int trails = L == 0 ? 1 : 2;
  double sp = clampSpeed(o.speed);
  std::ostringstream s;
  s << head(800, 450, "IGRIS core with ASCII orbit swarm");
  s << "<defs>\n"
    << "<radialGradient id=\"glow\"><stop offset=\"0\" stop-color=\"#FFFFFF\"/>"
    << "<stop offset=\"0.25\" stop-color=\"" << t.core << "\" stop-opacity=\"0.85\"/>"
    << "<stop offset=\"1\" stop-color=\"" << t.primary << "\" stop-opacity=\"0\"/></radialGradient>\n"
    << "<linearGradient id=\"flareH\"><stop offset=\"0\" stop-color=\"" << t.core << "\" stop-opacity=\"0\"/>"
    << "<stop offset=\"0.5\" stop-color=\"" << t.core << "\"/><stop offset=\"1\" stop-color=\""
    << t.core << "\" stop-opacity=\"0\"/></linearGradient>\n"
    << "<clipPath id=\"disc\"><circle cx=\"" << cx << "\" cy=\"" << cy << "\" r=\"200\"/></clipPath>\n"
    << "</defs>\n";
  s << "<rect width=\"800\" height=\"450\" rx=\"10\" fill=\"" << t.bg << "\"/>\n";

  // frame rings
  s << "<g fill=\"none\">\n"
    << "<circle cx=\"400\" cy=\"225\" r=\"205\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.55\" stroke-width=\"1.5\"/>\n"
    << "<circle cx=\"400\" cy=\"225\" r=\"212\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.3\" stroke-dasharray=\"2 8\">"
    << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"0 400 225\" to=\"360 400 225\" dur=\""
    << f(90 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n"
    << "<circle cx=\"400\" cy=\"225\" r=\"205\" stroke=\"" << t.core << "\" stroke-width=\"3\" stroke-dasharray=\"70 1218\" stroke-linecap=\"round\">"
    << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"0 400 225\" to=\"360 400 225\" dur=\""
    << f(26 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n"
    << "<circle cx=\"400\" cy=\"225\" r=\"205\" stroke=\"" << t.accent << "\" stroke-width=\"3\" stroke-dasharray=\"36 1252\" stroke-linecap=\"round\">"
    << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"360 400 225\" to=\"0 400 225\" dur=\""
    << f(38 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n</g>\n";

  if (o.system_core) {
    // scan line
    s << "<g clip-path=\"url(#disc)\"><rect x=\"200\" y=\"25\" width=\"400\" height=\"2\" fill=\"" << t.core
      << "\" opacity=\"0.35\"><animateTransform attributeName=\"transform\" type=\"translate\" values=\"0 0;0 400\" dur=\""
      << f(7 / sp) << "s\" repeatCount=\"indefinite\"/></rect></g>\n";
    // glow + pulse
    s << "<circle cx=\"400\" cy=\"225\" r=\"70\" fill=\"url(#glow)\"><animate attributeName=\"r\" values=\"60;82;60\" dur=\""
      << f(4 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n"
      << "<circle cx=\"400\" cy=\"225\" r=\"9\" fill=\"#FFFFFF\"><animate attributeName=\"opacity\" values=\"0.7;1;0.7\" dur=\""
      << f(2 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n";
    // rotating geometry
    auto poly = [&](int n, double r, double rot) {
      std::ostringstream p;
      for (int i = 0; i < n; ++i) {
        double a = rot + 2 * PI * i / n;
        p << f(cx + r * std::cos(a)) << "," << f(cy + r * std::sin(a)) << " ";
      }
      return p.str();
    };
    s << "<g fill=\"none\" stroke-width=\"1\">\n"
      << "<polygon points=\"" << poly(6, 40, 0) << "\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.9\">"
      << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"0 400 225\" to=\"360 400 225\" dur=\""
      << f(20 / sp) << "s\" repeatCount=\"indefinite\"/></polygon>\n"
      << "<polygon points=\"" << poly(3, 27, -PI / 2) << "\" stroke=\"" << t.accent << "\" stroke-opacity=\"0.9\">"
      << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"360 400 225\" to=\"0 400 225\" dur=\""
      << f(14 / sp) << "s\" repeatCount=\"indefinite\"/></polygon>\n"
      << "<polygon points=\"" << poly(4, 56, PI / 4) << "\" stroke=\"" << t.core << "\" stroke-opacity=\"0.5\" stroke-dasharray=\"4 6\">"
      << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"0 400 225\" to=\"360 400 225\" dur=\""
      << f(34 / sp) << "s\" repeatCount=\"indefinite\"/></polygon>\n</g>\n";
  }

  if (o.ascii_orbits) {
    const char* heads = "+*#=";
    const std::string palette[3] = {t.core, t.primary, t.fg};
    for (int i = 0; i < N; ++i) {
      double rx = 70 + (N > 1 ? i * (125.0 / (N - 1)) : 0);
      double ry = rx * (0.28 + 0.07 * (i % 4));
      double th = (180.0 * i / N) + 12;
      double a = th * PI / 180;
      double x1 = cx - rx * std::cos(a), y1 = cy - rx * std::sin(a);
      double x2 = cx + rx * std::cos(a), y2 = cy + rx * std::sin(a);
      int sweep = i % 2;
      std::ostringstream path;
      path << "M" << f(x1) << "," << f(y1) << " A" << f(rx) << "," << f(ry) << " " << f(th) << " 1," << sweep
           << " " << f(x2) << "," << f(y2) << " A" << f(rx) << "," << f(ry) << " " << f(th) << " 1," << sweep
           << " " << f(x1) << "," << f(y1) << "Z";
      bool crimson = (i % 4 == 3);
      const std::string& col = crimson ? t.accent : palette[i % 3];
      {  // faint ASCII track so the orbit reads as an ellipse (still only characters)
        double hh = (rx - ry) * (rx - ry) / ((rx + ry) * (rx + ry));
        double per = PI * (rx + ry) * (1 + 3 * hh / (10 + std::sqrt(4 - 3 * hh)));
        int cnt = int(per / 8.6) + 2;
        std::string dashes;
        for (int c = 0; c < cnt; ++c) dashes += (c % 5 == 4) ? ":" : "-";
        s << "<path id=\"o" << i << "\" d=\"" << path.str() << "\" fill=\"none\"/>\n"
          << "<text font-size=\"9\" letter-spacing=\"3.2\" fill=\"" << col << "\" opacity=\"0.32\" font-family=\""
          << esc(t.font) << "\"><textPath href=\"#o" << i << "\" xlink:href=\"#o" << i << "\">" << dashes
          << "</textPath></text>\n";
      }
      double dur = (9 + rx / 9.0) / sp;
      double fs = 11 + (i % 3);
      for (int j = 0; j < P; ++j) {
        double ph = dur * (double(j) / P);
        for (int k = 0; k <= trails; ++k) {
          double lag = k * dur * 0.018;
          const char* g = k == 0 ? nullptr : (k == 1 ? ":" : ".");
          std::string ch = g ? std::string(g) : std::string(1, heads[(i + j) % 4]);
          double op = k == 0 ? 0.95 : (k == 1 ? 0.55 : 0.3);
          s << "<text font-size=\"" << f(fs) << "\" fill=\"" << col << "\" opacity=\"" << f(op)
            << "\" text-anchor=\"middle\" dominant-baseline=\"central\" font-family=\"" << esc(t.font) << "\">"
            << "<animateMotion dur=\"" << f(dur) << "s\" begin=\"" << f(-ph + lag) << "s\" repeatCount=\"indefinite\" path=\""
            << path.str() << "\"/>" << esc(ch) << "</text>\n";
        }
      }
    }
  }
  if (o.system_core) {
    s << "<g opacity=\"0.8\"><rect x=\"180\" y=\"224.3\" width=\"440\" height=\"1.4\" fill=\"url(#flareH)\"/>"
      << "<rect x=\"399.3\" y=\"35\" width=\"1.4\" height=\"380\" fill=\"" << t.core << "\" opacity=\"0.5\"/>"
      << "<animate attributeName=\"opacity\" values=\"0.5;0.9;0.5\" dur=\"" << f(4 / sp) << "s\" repeatCount=\"indefinite\"/></g>\n";
  }
  s << "</svg>\n";
  return s.str();
}

// ---------- B + D: terminal boot sequence, ASCII symbol, scrolling logs, status ----------
inline std::string status_svg(const Theme& t, const Options& o, std::string project, std::string status) {
  (void)o;
  double sp = clampSpeed(o.speed);
  const double CYC = 16.0, D = CYC / sp, fs = 13, cw = 7.8, x0 = 250;
  if (project.size() > 28) project = project.substr(0, 28);
  if (status.size() > 28) status = status.substr(0, 28);
  std::ostringstream s;
  s << head(800, 260, "IGRIS system boot and status");
  s << "<defs>\n";
  struct Line { double t0; int len; std::string markup; };
  auto tag = [&](const std::string& a, const std::string& col) {
    return "<tspan fill=\"" + col + "\">" + esc(a) + "</tspan>";
  };
  std::vector<Line> lines = {
    {0.5, 14, "$ igris --boot"},
    {1.8, 24, tag("[ .. ]", t.primary) + " initializing core"},
    {3.2, 22, tag("[ .. ]", t.primary) + " loading modules"},
    {4.4, 11, tag("[ .. ]", t.primary) + " load"},
    {8.8, 20, tag("[ OK ]", t.core) + " system online"},
    {10.2, int(10 + project.size()), "project : " + tag(project, t.core)},
    {11.4, int(10 + status.size()), "status  : " + tag(status, t.accent)}};
  const double ys0 = 78, dy = 24;
  for (size_t k = 0; k < lines.size(); ++k) {
    double w = lines[k].len * cw + 6;
    double a = lines[k].t0 / CYC, b = (lines[k].t0 + 0.04 * lines[k].len) / CYC;
    s << "<clipPath id=\"c" << k << "\"><rect x=\"" << x0 << "\" y=\"" << f(ys0 + dy * k - 14)
      << "\" height=\"20\" width=\"0\"><animate attributeName=\"width\" values=\"0;0;" << f(w) << ";" << f(w)
      << ";0\" keyTimes=\"0;" << f2(a) << ";" << f2(b) << ";" << f2(15.0 / CYC) << ";1\" dur=\"" << f(D)
      << "s\" repeatCount=\"indefinite\"/></rect></clipPath>\n";
  }
  s << "<clipPath id=\"logclip\"><rect x=\"610\" y=\"56\" width=\"170\" height=\"170\"/></clipPath>\n</defs>\n";
  s << "<rect width=\"800\" height=\"260\" rx=\"10\" fill=\"" << t.bg << "\"/>\n"
    << "<rect x=\"1\" y=\"1\" width=\"798\" height=\"258\" rx=\"10\" fill=\"none\" stroke=\"" << t.primary
    << "\" stroke-opacity=\"0.6\"/>\n";
  s << "<g font-family=\"" << esc(t.font) << "\" font-size=\"" << f(fs) << "\">\n";
  s << "<text x=\"20\" y=\"28\" fill=\"" << t.fg << "\" fill-opacity=\"0.7\" letter-spacing=\"2\">SYS.IGRIS // STATUS</text>\n"
    << "<line x1=\"16\" y1=\"40\" x2=\"784\" y2=\"40\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.4\"/>\n";
  // ASCII symbol rows form one by one
  const char* sym[] = {"      /\\", "     /  \\", "    / /\\ \\", "   / /  \\ \\", "   \\ \\  / /", "    \\ \\/ /", "     \\  /", "      \\/"};
  for (int k = 0; k < 8; ++k) {
    double st = (0.4 + 0.25 * k) / CYC;
    s << "<text xml:space=\"preserve\" x=\"40\" y=\"" << f(72 + 16 * k) << "\" fill=\""
      << (k >= 3 && k <= 4 ? t.accent : t.core) << "\" opacity=\"0\">" << esc(sym[k])
      << "<animate attributeName=\"opacity\" values=\"0;0;1;1;0\" keyTimes=\"0;" << f2(st) << ";" << f2(st + 0.02)
      << ";0.94;1\" dur=\"" << f(D) << "s\" repeatCount=\"indefinite\"/></text>\n";
  }
  s << "<text xml:space=\"preserve\" x=\"40\" y=\"214\" fill=\"" << t.fg << "\" opacity=\"0.8\" letter-spacing=\"6\">I G R I S</text>\n";
  // typed terminal lines
  for (size_t k = 0; k < lines.size(); ++k) {
    double y = ys0 + dy * k;
    s << "<g clip-path=\"url(#c" << k << ")\"><text x=\"" << x0 << "\" y=\"" << f(y) << "\" fill=\"" << t.fg << "\">"
      << lines[k].markup << "</text></g>\n";
  }
  // progress bar on the "load" line
  double by = ys0 + dy * 3 - 10, bx = x0 + 11 * cw + 12;
  s << "<rect x=\"" << f(bx) << "\" y=\"" << f(by) << "\" width=\"180\" height=\"8\" fill=\"none\" stroke=\"" << t.primary
    << "\" stroke-opacity=\"0.6\" opacity=\"0\"><animate attributeName=\"opacity\" values=\"0;0;1;1;0\" keyTimes=\"0;" << f2(4.8 / CYC)
    << ";" << f2(5.0 / CYC) << ";" << f2(15.0 / CYC) << ";1\" dur=\"" << f(D) << "s\" repeatCount=\"indefinite\"/></rect>\n<rect x=\"" << f(bx) << "\" y=\"" << f(by) << "\" height=\"8\" width=\"0\" fill=\"" << t.core << "\">"
    << "<animate attributeName=\"width\" values=\"0;0;180;180;0\" keyTimes=\"0;" << f2(4.8 / CYC) << ";" << f2(8.4 / CYC)
    << ";" << f2(15.0 / CYC) << ";1\" dur=\"" << f(D) << "s\" repeatCount=\"indefinite\"/></rect>\n";
  // state tag
  s << "<text x=\"780\" y=\"28\" text-anchor=\"end\" fill=\"" << t.primary << "\">INITIALIZING"
    << "<animate attributeName=\"opacity\" values=\"1;1;0;0\" keyTimes=\"0;" << f2(8.6 / CYC) << ";" << f2(8.8 / CYC)
    << ";1\" dur=\"" << f(D) << "s\" repeatCount=\"indefinite\"/></text>\n"
    << "<text x=\"780\" y=\"28\" text-anchor=\"end\" fill=\"" << t.core << "\" opacity=\"0\">ONLINE"
    << "<animate attributeName=\"opacity\" values=\"0;0;1;1;0\" keyTimes=\"0;" << f2(8.8 / CYC) << ";" << f2(9.0 / CYC)
    << ";" << f2(15.0 / CYC) << ";1\" dur=\"" << f(D) << "s\" repeatCount=\"indefinite\"/></text>\n";
  // scrolling decorative log column
  s << "<g clip-path=\"url(#logclip)\" font-size=\"10\" fill=\"" << t.fg << "\" opacity=\"0.45\"><g>"
    << "<animateTransform attributeName=\"transform\" type=\"translate\" values=\"0 0;0 -168\" dur=\"" << f(12 / sp)
    << "s\" repeatCount=\"indefinite\"/>\n";
  const char* ev[] = {"core.tick", "swarm.sync", "hud.link", "mem.scan", "mod.poll", "io.wait"};
  for (int r = 0; r < 24; ++r) {
    char buf[64];
    std::snprintf(buf, sizeof buf, "%s  0x%04X", ev[r % 6], (unsigned)(0x1A40 + (r % 12) * 37));
    s << "<text x=\"612\" y=\"" << (68 + 14 * r) << "\">" << buf << "</text>\n";
  }
  s << "</g></g>\n</g>\n</svg>\n";
  return s.str();
}

// ---------- A: shadow swarm assembling into formations around a sigil ----------
inline std::string swarm_svg(const Theme& t, const Options& o) {
  const double cx = 400, cy = 100;
  int L = level(o.intensity);
  int n = L == 0 ? 24 : (L == 1 ? 48 : 80);
  double sp = clampSpeed(o.speed), D = 20.0 / sp;
  std::ostringstream s;
  s << head(800, 200, "IGRIS shadow swarm");
  s << "<rect width=\"800\" height=\"200\" rx=\"10\" fill=\"" << t.bg << "\"/>\n";
  s << "<g fill=\"none\" stroke-width=\"1.2\">\n"
    << "<polygon points=\"400,62 438,100 400,138 362,100\" stroke=\"" << t.accent << "\">"
    << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"0 400 100\" to=\"360 400 100\" dur=\""
    << f(16 / sp) << "s\" repeatCount=\"indefinite\"/></polygon>\n"
    << "<polygon points=\"400,80 420,100 400,120 380,100\" stroke=\"" << t.primary << "\"/>\n"
    << "<circle cx=\"400\" cy=\"100\" r=\"3\" fill=\"" << t.core << "\" stroke=\"none\"><animate attributeName=\"opacity\" values=\"0.5;1;0.5\" dur=\""
    << f(3 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n</g>\n";
  Rng rg(20261221);
  const char* kt = "0;0.14;0.22;0.30;0.38;0.52;0.62;0.82;1";
  std::string ks;
  for (int i = 0; i < 8; ++i) ks += std::string(i ? ";" : "") + "0.4 0 0.2 1";
  for (int i = 0; i < n; ++i) {
    double ang = 2 * PI * i / n;
    auto scatter = [&](double& x, double& y) { x = 30 + rg.next() * 740; y = 15 + rg.next() * 170; };
    double ax, ay, bx, by; scatter(ax, ay); scatter(bx, by);
    // ring waypoints: orbiting arc of ~180 degrees at r 66/72
    double px[9], py[9];
    px[0] = ax; py[0] = ay;
    for (int w = 0; w < 4; ++w) {
      double a = ang + w * PI / 3, r = 62 + (w % 2) * 10;
      px[1 + w] = cx + r * std::cos(a) * 2.2; py[1 + w] = cy + r * std::sin(a) * 0.9;
    }
    // diamond perimeter (|x|/90 + |y|/45 = 1) at angle position
    double u = std::fmod(double(i) / n * 4.0, 4.0); int side = int(u); double q = u - side;
    double vx[5] = {90, 0, -90, 0, 90}, vy[5] = {0, 45, 0, -45, 0};
    double dx = vx[side] + (vx[side + 1] - vx[side]) * q, dy = vy[side] + (vy[side + 1] - vy[side]) * q;
    px[5] = cx + dx; py[5] = cy + dy; px[6] = px[5]; py[6] = py[5];
    px[7] = bx; py[7] = by; px[8] = ax; py[8] = ay;
    std::string vxs, vys;
    for (int w = 0; w < 9; ++w) { vxs += (w ? ";" : "") + f(px[w]); vys += (w ? ";" : "") + f(py[w]); }
    double r = 1.4 + rg.next() * 1.8;
    const std::string& stroke = (i % 9 == 0) ? t.accent : ((i % 3 == 0) ? t.core : t.primary);
    s << "<circle r=\"" << f(r) << "\" fill=\"#120A24\" stroke=\"" << stroke << "\" stroke-width=\"0.8\" opacity=\"0\">"
      << "<animate attributeName=\"cx\" values=\"" << vxs << "\" keyTimes=\"" << kt << "\" calcMode=\"spline\" keySplines=\"" << ks
      << "\" dur=\"" << f(D) << "s\" repeatCount=\"indefinite\"/>"
      << "<animate attributeName=\"cy\" values=\"" << vys << "\" keyTimes=\"" << kt << "\" calcMode=\"spline\" keySplines=\"" << ks
      << "\" dur=\"" << f(D) << "s\" repeatCount=\"indefinite\"/>"
      << "<animate attributeName=\"opacity\" values=\"0;1;1;0\" keyTimes=\"0;0.05;0.95;1\" dur=\"" << f(D)
      << "s\" repeatCount=\"indefinite\"/></circle>\n";
  }
  s << "</svg>\n";
  return s.str();
}

}}  // namespace igris::anim
