// Phase 5: project showcase. Driven only by config values: nothing is assumed about the project.
// Swap the project block in profile.yml to showcase a different project.
#pragma once
#include <sstream>
#include <string>
#include <vector>
#include "animations.hpp"

namespace igris { namespace showcase {
using namespace igris::anim;

struct Project {
  std::string name, description, status, stage, repository_url;
  std::vector<std::string> stack, implemented, roadmap;
};

inline std::string md_text(const std::string& s) {  // keep user text from breaking Markdown/HTML
  std::string o;
  for (char c : s) {
    if (c == '<') o += "&lt;"; else if (c == '>') o += "&gt;";
    else if (c == '|') o += "\\|"; else if (c == '\n') o += ' ';
    else o += c;
  }
  return o;
}
inline std::string md_code(const std::string& s) {
  std::string o; for (char c : s) if (c != '`' && c != '\n') o += c;
  return "`" + o + "`";
}
inline bool blank(const std::string& s) { return s.find_first_not_of(" \t\r\n") == std::string::npos; }
inline std::vector<std::string> nonblank(const std::vector<std::string>& v) {
  std::vector<std::string> o; for (auto& x : v) if (!blank(x)) o.push_back(x); return o;
}
inline int stage_index(const std::string& st) {
  static const char* n[] = {"planning", "prototype", "alpha", "beta", "stable"};
  for (int i = 0; i < 5; ++i) if (st == n[i]) return i;
  return -1;
}

// Returns "" when there is nothing to show (section hidden). has_tracker tells the caller
// whether stage_svg() should be generated and referenced at stage_img.
inline std::string project_markdown(const Project& p, const std::string& stage_img, bool* has_tracker = nullptr) {
  auto stack = nonblank(p.stack); auto impl = nonblank(p.implemented); auto road = nonblank(p.roadmap);
  bool tracker = stage_index(p.stage) >= 0;
  if (has_tracker) *has_tracker = tracker;
  bool any = !blank(p.name) || !blank(p.description);
  if (!any) return "";
  std::ostringstream m;
  m << "## " << (blank(p.name) ? "Current project" : "Current project: " + md_text(p.name)) << "\n\n";
  if (!blank(p.description)) m << md_text(p.description) << "\n\n";
  if (!blank(p.status) || !blank(p.repository_url)) {
    m << "| | |\n|---|---|\n";
    if (!blank(p.status)) m << "| **Status** | " << md_text(p.status) << " |\n";
    if (!blank(p.repository_url)) m << "| **Repository** | [" << md_text(p.repository_url) << "](" << p.repository_url << ") |\n";
    m << "\n";
  }
  if (tracker) m << "<img src=\"" << stage_img << "\" width=\"100%\" alt=\"Development stage: " << md_text(p.stage) << "\">\n\n";
  if (!stack.empty()) {
    m << "**Stack:** ";
    for (size_t i = 0; i < stack.size(); ++i) m << (i ? ", " : "") << md_code(stack[i]);
    m << "\n\n";
  }
  if (!impl.empty()) { m << "**Implemented**\n\n"; for (auto& x : impl) m << "- " << md_text(x) << "\n"; m << "\n"; }
  if (!road.empty()) { m << "**Roadmap (planned, not yet implemented)**\n\n"; for (auto& x : road) m << "- " << md_text(x) << "\n"; m << "\n"; }
  return m.str();
}

inline std::string stage_svg(const Theme& t, const Options& o, const std::string& stage) {
  static const char* lab[] = {"Planning", "Prototype", "Alpha", "Beta", "Stable"};
  int cur = stage_index(stage);
  double sp = clampSpeed(o.speed);
  const int W = 1000, H = 100; const double x0 = 100, dx = 200;
  std::ostringstream s;
  s << head(W, H, std::string("Development stage: ") + (cur >= 0 ? lab[cur] : "unknown"));
  s << "<rect width=\"" << W << "\" height=\"" << H << "\" rx=\"8\" fill=\"" << t.bg << "\"/>\n";
  s << "<rect x=\"" << f(x0) << "\" y=\"39\" width=\"" << f(dx * 4) << "\" height=\"2\" fill=\"" << t.primary << "\" opacity=\"0.3\"/>\n";
  if (cur > 0) s << "<rect x=\"" << f(x0) << "\" y=\"39\" width=\"" << f(dx * cur) << "\" height=\"2\" fill=\"" << t.primary << "\"/>\n";
  for (int i = 0; i < 5; ++i) {
    double x = x0 + dx * i;
    bool done = i < cur, now = i == cur;
    const std::string& col = now ? t.core : (done ? t.primary : t.fg);
    s << "<circle cx=\"" << f(x) << "\" cy=\"40\" r=\"" << (now ? 10 : 7) << "\" fill=\"" << (done || now ? col : t.bg) << "\" stroke=\"" << col
      << "\" stroke-width=\"2\" opacity=\"" << (done || now ? "1" : "0.35") << "\"/>\n";
    if (now)
      s << "<circle cx=\"" << f(x) << "\" cy=\"40\" r=\"10\" fill=\"none\" stroke=\"" << t.core << "\"><animate attributeName=\"r\" values=\"10;24;10\" dur=\""
        << f(2.6 / sp) << "s\" repeatCount=\"indefinite\"/><animate attributeName=\"opacity\" values=\"0.8;0;0.8\" dur=\"" << f(2.6 / sp)
        << "s\" repeatCount=\"indefinite\"/></circle>\n";
    s << "<text x=\"" << f(x) << "\" y=\"80\" text-anchor=\"middle\" font-family=\"" << esc(t.font) << "\" font-size=\"20\" letter-spacing=\"2\" fill=\""
      << (now ? t.core : t.fg) << "\" opacity=\"" << (now ? "1" : (done ? "0.8" : "0.4")) << "\">" << lab[i] << "</text>\n";
  }
  s << "</svg>\n";
  return s.str();
}

}}  // namespace igris::showcase
