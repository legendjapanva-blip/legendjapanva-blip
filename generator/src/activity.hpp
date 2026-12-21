// Contribution graphics built from GitHub GraphQL contribution data.
// No network code here: a workflow (or you) saves the JSON, this reads it.
#pragma once
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include "animations.hpp"

namespace igris { namespace activity {
using namespace igris::anim;

struct Day { std::string date; int count = 0; int weekday = 0; };
struct Data {
  std::vector<Day> days;
  long total = -1, commits = -1, prs = -1, issues = -1, repos = -1;
  bool ok() const { return days.size() >= 7; }
};

inline long find_int(const std::string& j, const std::string& key, size_t from = 0, size_t* endpos = nullptr) {
  std::string k = "\"" + key + "\"";
  size_t p = j.find(k, from);
  if (p == std::string::npos) return -1;
  p += k.size();
  while (p < j.size() && (j[p] == ' ' || j[p] == ':' || j[p] == '\n' || j[p] == '\r' || j[p] == '\t')) ++p;
  if (p >= j.size() || !std::isdigit((unsigned char)j[p])) return -1;
  long v = 0;
  while (p < j.size() && std::isdigit((unsigned char)j[p])) v = v * 10 + (j[p++] - '0');
  if (endpos) *endpos = p;
  return v;
}
// Expects the field order requested by the workflow query: contributionCount, date, weekday.
inline Data parse(const std::string& j) {
  Data d; size_t pos = 0;
  for (;;) {
    size_t e = 0; long c = find_int(j, "contributionCount", pos, &e);
    if (c < 0) break;
    Day x; x.count = (int)c;
    size_t q = j.find("\"date\"", e);
    if (q == std::string::npos) break;
    q = j.find('"', q + 6);
    if (q == std::string::npos || q + 11 > j.size()) break;
    x.date = j.substr(q + 1, 10);
    size_t e2 = q + 11; long w = find_int(j, "weekday", q, &e2);
    x.weekday = w < 0 ? 0 : (int)w;
    d.days.push_back(x); pos = e2 > e ? e2 : e + 1;
  }
  d.total = find_int(j, "totalContributions");
  d.commits = find_int(j, "totalCommitContributions");
  d.prs = find_int(j, "totalPullRequestContributions");
  d.issues = find_int(j, "totalIssueContributions");
  d.repos = find_int(j, "totalRepositoryContributions");
  if (d.total < 0) { d.total = 0; for (auto& x : d.days) d.total += x.count; }
  return d;
}

struct Stats { long total = 0; int cur = 0, longest = 0, active = 0, peak = 0, peak_week = 0, maxc = 0; std::vector<int> weekly; int weeks = 0; };
inline Stats stats(const Data& d) {
  Stats s; if (!d.ok()) return s;
  int w0 = d.days[0].weekday, run = 0;
  s.weeks = ((int)d.days.size() + w0 + 6) / 7; s.weekly.assign(s.weeks, 0);
  for (size_t i = 0; i < d.days.size(); ++i) {
    int c = d.days[i].count, w = ((int)i + w0) / 7;
    s.total += c; s.weekly[w] += c;
    if (c > s.maxc) s.maxc = c;
    if (c > 0) { ++s.active; ++run; s.longest = std::max(s.longest, run); } else run = 0;
  }
  // current streak: today may still be empty, so start from yesterday in that case
  int i = (int)d.days.size() - 1;
  if (d.days[i].count == 0) --i;
  for (; i >= 0 && d.days[i].count > 0; --i) ++s.cur;
  for (int w = 0; w < s.weeks; ++w) if (s.weekly[w] > s.peak) { s.peak = s.weekly[w]; s.peak_week = w; }
  return s;
}

// ---- colour helpers ----
inline void rgb(const std::string& h, int& r, int& g, int& b) {
  unsigned v = (unsigned)std::strtoul(h.c_str() + (h[0] == '#' ? 1 : 0), nullptr, 16);
  r = (v >> 16) & 255; g = (v >> 8) & 255; b = v & 255;
}
inline std::string mix(const std::string& a, const std::string& b, double t) {
  int r1, g1, b1, r2, g2, b2; rgb(a, r1, g1, b1); rgb(b, r2, g2, b2);
  char buf[16]; std::snprintf(buf, sizeof buf, "#%02X%02X%02X", int(r1 + (r2 - r1) * t + .5), int(g1 + (g2 - g1) * t + .5), int(b1 + (b2 - b1) * t + .5));
  return buf;
}
inline int lvl(int c, int mx) {
  if (c <= 0 || mx <= 0) return 0;
  int l = (int)std::ceil(4.0 * std::sqrt((double)c / mx)); return l < 1 ? 1 : (l > 4 ? 4 : l);
}
inline std::string ramp(const Theme& t, int l) {
  switch (l) { case 1: return mix(t.primary, t.bg, 0.5); case 2: return t.primary; case 3: return mix(t.primary, t.core, 0.55); default: return t.core; }
}
inline std::string thousands(long v) {
  std::string s = std::to_string(v), o; int n = 0;
  for (int i = (int)s.size() - 1; i >= 0; --i) { o.insert(o.begin(), s[i]); if (++n % 3 == 0 && i > 0) o.insert(o.begin(), ','); }
  return o;
}
inline const char* month_name(const std::string& date) {
  static const char* m[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  int mm = std::atoi(date.substr(5, 2).c_str()); return (mm >= 1 && mm <= 12) ? m[mm - 1] : "";
}
inline int day_of_month(const std::string& date) { return std::atoi(date.substr(8, 2).c_str()); }
inline std::string cat(const std::string& a) { return a; }

// ---- placeholder shown until the first successful data sync (never fake data) ----
inline std::string placeholder_svg(const Theme& t, int w, int h, const std::string& title) {
  std::ostringstream s; s << head(w, h, title);
  s << "<rect width=\"" << w << "\" height=\"" << h << "\" rx=\"10\" fill=\"" << t.bg << "\"/><rect x=\"0.5\" y=\"0.5\" width=\"" << w - 1 << "\" height=\"" << h - 1
    << "\" rx=\"10\" fill=\"none\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.4\"/>\n<g font-family=\"" << esc(t.font) << "\" text-anchor=\"middle\" fill=\"" << t.fg << "\">"
    << "<text x=\"" << w / 2 << "\" y=\"" << h / 2 - 6 << "\" font-size=\"20\" letter-spacing=\"4\" opacity=\"0.8\">" << esc(title) << "</text>"
    << "<text x=\"" << w / 2 << "\" y=\"" << h / 2 + 22 << "\" font-size=\"15\" opacity=\"0.5\">syncing contribution data...</text>"
    << "<animate attributeName=\"opacity\" values=\"1;0.55;1\" dur=\"3s\" repeatCount=\"indefinite\"/></g>\n</svg>\n";
  return s.str();
}

// ---------- 3D contribution skyline ----------
inline std::string skyline_svg(const Theme& t, const Options& o, const Data& d, const Stats& st) {
  const int W = 1000, H = 250; const double cw = 17.0, bw = 13.5, ox = 4.0, oy = 4.0, dx = 4.0, dy = 8.0, Hmax = 76;
  const double X0 = 26 + 6 * dx, Y0 = 112; double sp = clampSpeed(o.speed);
  int w0 = d.days[0].weekday; int mx = st.maxc;
  std::ostringstream s; s << head(W, H, "Contribution skyline");
  s << "<defs>\n";
  for (int l = 1; l <= 4; ++l) {
    std::string c = ramp(t, l);
    s << "<linearGradient id=\"gf" << l << "\" x1=\"0\" y1=\"0\" x2=\"0\" y2=\"1\"><stop offset=\"0\" stop-color=\"" << mix(c, "#FFFFFF", 0.12) << "\"/><stop offset=\"1\" stop-color=\""
      << mix(c, "#000000", 0.45) << "\"/></linearGradient>\n"
      << "<linearGradient id=\"gr" << l << "\" x1=\"0\" y1=\"0\" x2=\"0\" y2=\"1\"><stop offset=\"0\" stop-color=\"" << mix(c, "#000000", 0.5) << "\"/><stop offset=\"1\" stop-color=\""
      << mix(c, "#000000", 0.78) << "\"/></linearGradient>\n";
  }
  s << "<linearGradient id=\"sweep\"><stop offset=\"0\" stop-color=\"#FFFFFF\" stop-opacity=\"0\"/><stop offset=\"0.5\" stop-color=\"#FFFFFF\" stop-opacity=\"0.55\"/><stop offset=\"1\" stop-color=\"#FFFFFF\" stop-opacity=\"0\"/></linearGradient>\n"
    << "<radialGradient id=\"sky\" cx=\"0.5\" cy=\"1\" r=\"0.9\"><stop offset=\"0\" stop-color=\"" << t.primary << "\" stop-opacity=\"0.18\"/><stop offset=\"1\" stop-color=\"" << t.bg << "\" stop-opacity=\"0\"/></radialGradient>\n";
  // bars live in <defs> so the light sweep can reuse their exact silhouette as a mask
  s << "<g id=\"bars\">\n";
  std::string tiles;
  int peakIdx = -1, peakC = 0;
  for (size_t i = 0; i < d.days.size(); ++i) if (d.days[i].count > peakC) { peakC = d.days[i].count; peakIdx = (int)i; }
  struct B { int w, dd; double h; int l; int idx; };
  std::vector<B> bars;
  for (size_t i = 0; i < d.days.size(); ++i) {
    int w = ((int)i + w0) / 7, dd = ((int)i + w0) % 7; double X = X0 + w * cw - dd * dx, Y = Y0 + dd * dy;
    tiles += "M" + f(X) + "," + f(Y) + "h" + f(bw) + "l" + f(ox) + "," + f(-oy) + "h" + f(-bw) + "z";
    if (d.days[i].count > 0) bars.push_back({w, dd, 6 + (Hmax - 6) * std::pow((double)d.days[i].count / mx, 0.7), lvl(d.days[i].count, mx), (int)i});
  }
  std::sort(bars.begin(), bars.end(), [](const B& a, const B& b) { return a.dd != b.dd ? a.dd < b.dd : a.w < b.w; });
  for (auto& b : bars) {
    double X = X0 + b.w * cw - b.dd * dx, Y = Y0 + b.dd * dy, h = b.h, bg = 0.25 + b.w * 0.028 + b.dd * 0.03;
    bool pk = b.idx == peakIdx;
    std::string top = pk ? mix(t.accent, "#FFFFFF", 0.25) : mix(ramp(t, b.l), "#FFFFFF", 0.42);
    s << "<g transform=\"translate(" << f(X) << "," << f(Y) << ")\"><g transform=\"scale(1 0.001)\">"
      << "<animateTransform attributeName=\"transform\" type=\"scale\" values=\"1 0.001;1 1\" keyTimes=\"0;1\" calcMode=\"spline\" keySplines=\"0.2 0.8 0.2 1\" dur=\"0.9s\" begin=\"" << f(bg)
      << "s\" fill=\"freeze\"/>"
      << "<polygon points=\"0,0 " << f(bw) << ",0 " << f(bw) << "," << f(-h) << " 0," << f(-h) << "\" fill=\"url(#gf" << b.l << ")\"/>"
      << "<polygon points=\"" << f(bw) << ",0 " << f(bw + ox) << "," << f(-oy) << " " << f(bw + ox) << "," << f(-h - oy) << " " << f(bw) << "," << f(-h) << "\" fill=\"url(#gr" << b.l << ")\"/>"
      << "<polygon points=\"0," << f(-h) << " " << f(bw) << "," << f(-h) << " " << f(bw + ox) << "," << f(-h - oy) << " " << f(ox) << "," << f(-h - oy) << "\" fill=\"" << top << "\">";
    if (pk) s << pulse("fill", mix(t.accent, "#FFFFFF", 0.25) + ";#FFFFFF;" + mix(t.accent, "#FFFFFF", 0.25), 2.4 / sp);
    s << "</polygon></g></g>\n";
  }
  s << "</g>\n";
  s << "<mask id=\"bm\" maskUnits=\"userSpaceOnUse\" x=\"0\" y=\"0\" width=\"" << W << "\" height=\"" << H << "\" style=\"mask-type:alpha\"><use href=\"#bars\" xlink:href=\"#bars\"/></mask>\n</defs>\n";
  s << "<rect width=\"" << W << "\" height=\"" << H << "\" rx=\"10\" fill=\"" << t.bg << "\"/><rect width=\"" << W << "\" height=\"" << H << "\" rx=\"10\" fill=\"url(#sky)\"/>\n";
  s << "<path d=\"" << tiles << "\" fill=\"" << mix(t.bg, t.fg, 0.08) << "\"/>\n";
  s << "<use href=\"#bars\" xlink:href=\"#bars\"/>\n";
  s << "<g mask=\"url(#bm)\" style=\"mix-blend-mode:screen\"><g><animateTransform attributeName=\"transform\" type=\"translate\" values=\"-260 0;1260 0\" dur=\"" << f(9 / sp)
    << "s\" begin=\"1.5s\" repeatCount=\"indefinite\"/><rect x=\"0\" y=\"0\" width=\"220\" height=\"" << H << "\" fill=\"url(#sweep)\" transform=\"skewX(-28)\"/></g></g>\n";
  // labels
  s << "<g font-family=\"" << esc(t.font) << "\"><text x=\"26\" y=\"26\" font-size=\"16\" letter-spacing=\"3\" fill=\"" << t.fg << "\" opacity=\"0.7\">CONTRIBUTION SKYLINE</text>"
    << "<text x=\"974\" y=\"26\" text-anchor=\"end\" font-size=\"16\" fill=\"" << t.core << "\">" << thousands(st.total) << " contributions, last 12 months</text>\n";
  int lastM = -1;
  for (size_t i = 0; i < d.days.size(); ++i) {
    int mm = std::atoi(d.days[i].date.substr(5, 2).c_str());
    if (mm != lastM && day_of_month(d.days[i].date) <= 7) {
      lastM = mm; int w = ((int)i + w0) / 7;
      s << "<text x=\"" << f(X0 + w * cw - 6 * dx) << "\" y=\"" << f(Y0 + 6 * dy + 26) << "\" font-size=\"14\" fill=\"" << t.fg << "\" opacity=\"0.55\">" << month_name(d.days[i].date) << "</text>";
    }
  }
  s << "\n<text x=\"26\" y=\"236\" font-size=\"13\" fill=\"" << t.fg << "\" opacity=\"0.45\">Less</text>";
  for (int l = 1; l <= 4; ++l) s << "<rect x=\"" << 62 + (l - 1) * 16 << "\" y=\"226\" width=\"11\" height=\"11\" rx=\"2\" fill=\"" << ramp(t, l) << "\"/>";
  s << "<text x=\"132\" y=\"236\" font-size=\"13\" fill=\"" << t.fg << "\" opacity=\"0.45\">More</text></g>\n</svg>\n";
  return s.str();
}

// ---------- weekly activity wave + stat cards ----------
inline std::string activity_svg(const Theme& t, const Options& o, const Data& d, const Stats& st) {
  const int W = 1000; double sp = clampSpeed(o.speed);
  bool extra = d.commits >= 0 || d.prs >= 0 || d.issues >= 0 || d.repos >= 0;
  const int H = extra ? 300 : 276;
  const double cx0 = 30, cx1 = 970, cy1 = 238, ch = 112;
  int n = (int)st.weekly.size(); int vmax = std::max(1, st.peak);
  std::vector<double> X(n), Y(n);
  for (int i = 0; i < n; ++i) { X[i] = cx0 + (n > 1 ? i * (cx1 - cx0) / (n - 1) : 0); Y[i] = cy1 - ch * (double)st.weekly[i] / vmax; }
  std::ostringstream line;
  line << "M" << f(X[0]) << "," << f(Y[0]);
  for (int i = 0; i + 1 < n; ++i) {
    int a = std::max(0, i - 1), b = i, c = i + 1, e = std::min(n - 1, i + 2);
    line << " C" << f(X[b] + (X[c] - X[a]) / 6) << "," << f(Y[b] + (Y[c] - Y[a]) / 6) << " " << f(X[c] - (X[e] - X[b]) / 6) << "," << f(Y[c] - (Y[e] - Y[b]) / 6) << " " << f(X[c]) << "," << f(Y[c]);
  }
  std::ostringstream s; s << head(W, H, "Contribution activity");
  s << "<defs>" << blur_filter("b4", 4) << blur_filter("b8", 8) << "\n"
    << "<linearGradient id=\"lg\" gradientUnits=\"userSpaceOnUse\" x1=\"" << f(cx0) << "\" x2=\"" << f(cx1) << "\" y1=\"0\" y2=\"0\"><stop offset=\"0\" stop-color=\"" << t.primary << "\"/><stop offset=\"1\" stop-color=\"" << t.core << "\"/></linearGradient>\n"
    << "<linearGradient id=\"ar\" x1=\"0\" y1=\"0\" x2=\"0\" y2=\"1\"><stop offset=\"0\" stop-color=\"" << t.primary << "\" stop-opacity=\"0.5\"/><stop offset=\"1\" stop-color=\"" << t.primary << "\" stop-opacity=\"0\"/></linearGradient>\n"
    << "</defs>\n<rect width=\"" << W << "\" height=\"" << H << "\" rx=\"10\" fill=\"" << t.bg << "\"/>\n";
  struct Chip { const char* lab; std::string val; std::string sub; };
  Chip chips[4] = {{"CONTRIBUTIONS", thousands(st.total), "last 12 months"}, {"CURRENT STREAK", std::to_string(st.cur), st.cur == 1 ? "day" : "days"},
                   {"LONGEST STREAK", std::to_string(st.longest), st.longest == 1 ? "day" : "days"}, {"ACTIVE DAYS", std::to_string(st.active), "of " + std::to_string(d.days.size())}};
  for (int i = 0; i < 4; ++i) {
    double x = 20 + i * 245, y = 16;
    s << "<g opacity=\"0\"><animate attributeName=\"opacity\" from=\"0\" to=\"1\" dur=\"0.7s\" begin=\"" << f(0.15 * i) << "s\" fill=\"freeze\"/>"
      << "<animateTransform attributeName=\"transform\" type=\"translate\" from=\"0 10\" to=\"0 0\" dur=\"0.7s\" begin=\"" << f(0.15 * i) << "s\" fill=\"freeze\" calcMode=\"spline\" keyTimes=\"0;1\" keySplines=\"0.2 0.8 0.2 1\"/>"
      << "<rect x=\"" << f(x) << "\" y=\"" << f(y) << "\" width=\"225\" height=\"84\" rx=\"8\" fill=\"" << mix(t.bg, t.primary, 0.1) << "\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.45\"/>"
      << "<rect x=\"" << f(x) << "\" y=\"" << f(y + 14) << "\" width=\"3\" height=\"56\" fill=\"" << (i == 1 ? t.accent : t.core) << "\"/>"
      << "<text x=\"" << f(x + 18) << "\" y=\"" << f(y + 26) << "\" font-family=\"" << esc(t.font) << "\" font-size=\"13\" letter-spacing=\"2\" fill=\"" << t.fg << "\" opacity=\"0.6\">" << chips[i].lab << "</text>"
      << "<text x=\"" << f(x + 18) << "\" y=\"" << f(y + 64) << "\" font-family=\"" << esc(t.title_font) << "\" font-size=\"36\" font-weight=\"300\" fill=\"" << t.fg << "\">" << esc(chips[i].val) << "</text>"
      << "<text x=\"" << f(x + 207) << "\" y=\"" << f(y + 64) << "\" text-anchor=\"end\" font-family=\"" << esc(t.font) << "\" font-size=\"14\" fill=\"" << t.core << "\" opacity=\"0.8\">" << esc(chips[i].sub) << "</text></g>\n";
  }
  for (int k = 0; k <= 3; ++k) s << "<line x1=\"" << f(cx0) << "\" x2=\"" << f(cx1) << "\" y1=\"" << f(cy1 - ch * k / 3.0) << "\" y2=\"" << f(cy1 - ch * k / 3.0) << "\" stroke=\"" << t.primary << "\" stroke-opacity=\"" << (k == 0 ? "0.5" : "0.15") << "\"/>\n";
  s << "<path d=\"" << line.str() << " L" << f(cx1) << "," << f(cy1) << " L" << f(cx0) << "," << f(cy1) << " Z\" fill=\"url(#ar)\" opacity=\"0\"><animate attributeName=\"opacity\" from=\"0\" to=\"1\" dur=\"1.2s\" begin=\"1.6s\" fill=\"freeze\"/></path>\n";
  for (int pass = 0; pass < 2; ++pass)
    s << "<path d=\"" << line.str() << "\" pathLength=\"1000\" fill=\"none\" stroke=\"url(#lg)\" stroke-width=\"" << (pass ? "2.5" : "7") << "\" stroke-linecap=\"round\" stroke-linejoin=\"round\""
      << (pass ? "" : " filter=\"url(#b4)\" opacity=\"0.6\"") << " stroke-dasharray=\"1000\" stroke-dashoffset=\"1000\"><animate attributeName=\"stroke-dashoffset\" from=\"1000\" to=\"0\" dur=\"2.4s\" begin=\"0.4s\" fill=\"freeze\" calcMode=\"spline\" keyTimes=\"0;1\" keySplines=\"0.4 0 0.2 1\"/></path>\n";
  if (st.peak > 0) {
    double px = X[st.peak_week], py = Y[st.peak_week]; bool left = px > 800;
    s << "<g opacity=\"0\"><animate attributeName=\"opacity\" from=\"0\" to=\"1\" dur=\"0.6s\" begin=\"2.6s\" fill=\"freeze\"/>"
      << "<circle cx=\"" << f(px) << "\" cy=\"" << f(py) << "\" r=\"4\" fill=\"" << t.accent << "\"/><circle cx=\"" << f(px) << "\" cy=\"" << f(py) << "\" r=\"4\" fill=\"none\" stroke=\"" << t.accent << "\">"
      << "<animate attributeName=\"r\" values=\"4;16;4\" dur=\"" << f(2.6 / sp) << "s\" repeatCount=\"indefinite\"/><animate attributeName=\"opacity\" values=\"0.9;0;0.9\" dur=\"" << f(2.6 / sp) << "s\" repeatCount=\"indefinite\"/></circle>"
      << "<text x=\"" << f(px + (left ? -12 : 12)) << "\" y=\"" << f(py + 5) << "\" text-anchor=\"" << (left ? "end" : "start") << "\" font-family=\"" << esc(t.font) << "\" font-size=\"14\" fill=\"" << t.fg << "\">peak week: " << st.peak << "</text></g>\n";
  }
  int lastM = -1; int w0 = d.days[0].weekday;
  s << "<g font-family=\"" << esc(t.font) << "\" font-size=\"13\" fill=\"" << t.fg << "\" opacity=\"0.5\">";
  for (size_t i = 0; i < d.days.size(); ++i) {
    int mm = std::atoi(d.days[i].date.substr(5, 2).c_str());
    if (mm != lastM && day_of_month(d.days[i].date) <= 7) { lastM = mm; int w = ((int)i + w0) / 7; if (w < n) s << "<text x=\"" << f(X[w]) << "\" y=\"" << f(cy1 + 20) << "\">" << month_name(d.days[i].date) << "</text>"; }
  }
  s << "</g>\n";
  if (extra) {
    std::string line2; auto add = [&](const char* name, long v) { if (v >= 0) line2 += (line2.empty() ? "" : "   |   ") + std::string(name) + " " + thousands(v); };
    add("commits", d.commits); add("pull requests", d.prs); add("issues", d.issues); add("new repositories", d.repos);
    s << "<text x=\"500\" y=\"" << H - 12 << "\" text-anchor=\"middle\" font-family=\"" << esc(t.font) << "\" font-size=\"15\" fill=\"" << t.fg << "\" opacity=\"0.6\">" << esc(line2) << "</text>\n";
  }
  s << "</svg>\n"; return s.str();
}

// ---------- trace: a light travels the calendar and ignites active days ----------
inline std::string trace_svg(const Theme& t, const Options& o, const Data& d, const Stats& st) {
  const int W = 1000; const double pitch = 18, cs = 14.5; double sp = clampSpeed(o.speed);
  int nw = st.weeks, w0 = d.days[0].weekday; const double x0 = (W - nw * pitch) / 2, y0 = 40; const int H = 186;
  const double CYC = 16.0 / sp, TF = 0.80; int mx = st.maxc;
  std::string zero = mix(t.bg, t.fg, 0.09);
  std::ostringstream s; s << head(W, H, "Contribution trace");
  s << "<defs>" << blur_filter("b3", 3) << blur_filter("b7", 7) << "</defs>\n<rect width=\"" << W << "\" height=\"" << H << "\" rx=\"10\" fill=\"" << t.bg << "\"/>\n"
    << "<text x=\"26\" y=\"26\" font-family=\"" << esc(t.font) << "\" font-size=\"16\" letter-spacing=\"3\" fill=\"" << t.fg << "\" opacity=\"0.7\">ACTIVITY TRACE</text>\n";
  double L = (nw - 1) * (7 * pitch) + 6 * pitch;
  for (size_t i = 0; i < d.days.size(); ++i) {
    int w = ((int)i + w0) / 7, r = ((int)i + w0) % 7; double x = x0 + w * pitch, y = y0 + r * pitch, c = d.days[i].count;
    s << "<rect x=\"" << f(x) << "\" y=\"" << f(y) << "\" width=\"" << f(cs) << "\" height=\"" << f(cs) << "\" rx=\"3\" fill=\"" << zero << "\"";
    if (c > 0) {
      double sPos = w * (7 * pitch) + (w % 2 == 0 ? r * pitch : (6 - r) * pitch), a = (sPos / L) * TF;
      std::string col = ramp(t, lvl((int)c, mx));
      s << "><animate attributeName=\"fill\" values=\"" << zero << ";" << zero << ";#FFFFFF;" << col << ";" << col << ";" << zero << "\" keyTimes=\"0;" << f2(a) << ";" << f2(a + 0.004) << ";"
        << f2(a + 0.03) << ";0.93;1\" dur=\"" << f(CYC) << "s\" repeatCount=\"indefinite\"/></rect>\n";
    } else s << "/>\n";
  }
  std::ostringstream path; path << "M" << f(x0 + cs / 2) << "," << f(y0 + cs / 2);
  for (int c = 0; c < nw; ++c) {
    path << " V" << f(y0 + cs / 2 + (c % 2 == 0 ? 6 : 0) * pitch);
    if (c + 1 < nw) path << " h" << f(pitch);
  }
  for (int k = 3; k >= 0; --k) {
    double lag = k * 0.012;
    s << "<g opacity=\"0\">" << "<animateMotion dur=\"" << f(CYC) << "s\" repeatCount=\"indefinite\" path=\"" << path.str() << "\" keyPoints=\"0;0;1;1\" keyTimes=\"0;" << f2(lag) << ";" << f2(TF + lag) << ";1\" calcMode=\"linear\"/>"
      << "<animate attributeName=\"opacity\" values=\"0;" << (k == 0 ? "1" : f(0.5 / k)) << ";" << (k == 0 ? "1" : f(0.5 / k)) << ";0;0\" keyTimes=\"0;" << f2(lag + 0.002) << ";" << f2(TF + lag) << ";" << f2(TF + lag + 0.02) << ";1\" dur=\"" << f(CYC) << "s\" repeatCount=\"indefinite\"/>";
    if (k == 0) s << "<circle r=\"14\" fill=\"" << t.core << "\" opacity=\"0.5\" filter=\"url(#b7)\"/><circle r=\"5\" fill=\"#FFFFFF\" filter=\"url(#b3)\"/>";
    else s << "<circle r=\"" << f(5 - k) << "\" fill=\"" << t.core << "\"/>";
    s << "</g>\n";
  }
  s << "</svg>\n"; return s.str();
}

}}  // namespace igris::activity
