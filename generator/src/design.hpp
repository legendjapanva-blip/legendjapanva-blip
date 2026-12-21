// Phase 4: header banner, avatar frame and footer. Images are embedded as data URIs
// because GitHub does not load external files from an SVG shown in <img>.
#pragma once
#include <algorithm>
#include <fstream>
#include <iterator>
#include "animations.hpp"

namespace igris { namespace design {
using namespace igris::anim;

struct Identity {
  std::string name = "SYLVARQ.IGRIS", tagline = "", project = "IGRIS", status = "",
              github = "", banner_path = "", pfp_path = "";
};

inline std::string read_file(const std::string& p) {
  std::ifstream in(p, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}
inline std::string b64(const std::string& d) {
  static const char* T = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  std::string o; size_t i = 0;
  for (; i + 2 < d.size(); i += 3) {
    unsigned v = ((unsigned char)d[i] << 16) | ((unsigned char)d[i + 1] << 8) | (unsigned char)d[i + 2];
    o += T[v >> 18]; o += T[(v >> 12) & 63]; o += T[(v >> 6) & 63]; o += T[v & 63];
  }
  if (i + 1 == d.size()) { unsigned v = (unsigned char)d[i] << 16; o += T[v >> 18]; o += T[(v >> 12) & 63]; o += "=="; }
  else if (i + 2 == d.size()) {
    unsigned v = ((unsigned char)d[i] << 16) | ((unsigned char)d[i + 1] << 8);
    o += T[v >> 18]; o += T[(v >> 12) & 63]; o += T[(v >> 6) & 63]; o += '=';
  }
  return o;
}
struct Img { std::string uri; int w = 0, h = 0; bool ok() const { return !uri.empty(); } };
inline Img load_image(const std::string& path) {
  Img im; if (path.empty()) return im;
  std::string d = read_file(path); if (d.size() < 24) return im;
  auto u8 = [&](size_t i) { return (unsigned char)d[i]; };
  std::string mime;
  if (u8(0) == 0x89 && d.compare(1, 3, "PNG") == 0) {
    mime = "image/png";
    im.w = (u8(16) << 24) | (u8(17) << 16) | (u8(18) << 8) | u8(19);
    im.h = (u8(20) << 24) | (u8(21) << 16) | (u8(22) << 8) | u8(23);
  } else if (u8(0) == 0xFF && u8(1) == 0xD8) {
    mime = "image/jpeg";
    size_t i = 2;
    while (i + 9 < d.size()) {
      if (u8(i) != 0xFF) { ++i; continue; }
      unsigned m = u8(i + 1);
      if (m >= 0xC0 && m <= 0xCF && m != 0xC4 && m != 0xC8 && m != 0xCC) {
        im.h = (u8(i + 5) << 8) | u8(i + 6); im.w = (u8(i + 7) << 8) | u8(i + 8); break;
      }
      i += 2 + ((u8(i + 2) << 8) | u8(i + 3));
    }
  } else return im;  // unsupported format: caller falls back gracefully
  if (im.w <= 0 || im.h <= 0) { im.w = 16; im.h = 9; }
  im.uri = "data:" + mime + ";base64," + b64(d);
  return im;
}
inline std::string upper(std::string s) { for (auto& c : s) c = (char)std::toupper((unsigned char)c); return s; }

// ---------- header ----------
inline std::string header_svg(const Theme& t, const Options& o, const Identity& id) {
  const int W = 1000, H = 320;
  double sp = clampSpeed(o.speed);
  Img bn = load_image(id.banner_path);
  double bw = 0;
  if (bn.ok()) bw = std::min(double(H) * bn.w / bn.h, W * 0.58);
  double tx = bn.ok() ? bw - 150 : 60;
  if (tx < 300 && bn.ok()) tx = 300;
  std::string name = id.name.empty() ? "IGRIS" : id.name;
  double fs = std::max(28.0, std::min(56.0, 600.0 / (name.size() * 0.78)));
  std::ostringstream s;
  s << head(W, H, name + " - GitHub profile header");
  s << "<defs>\n"
    << "<linearGradient id=\"fade\" x1=\"0\" x2=\"1\"><stop offset=\"0\" stop-color=\"#fff\"/><stop offset=\"0.5\" stop-color=\"#fff\"/>"
    << "<stop offset=\"1\" stop-color=\"#000\"/></linearGradient>\n"
    << "<mask id=\"bm\"><rect width=\"" << f(bw) << "\" height=\"" << H << "\" fill=\"url(#fade)\"/></mask>\n"
    << "<radialGradient id=\"leak\" cx=\"0.88\" cy=\"0.1\" r=\"0.7\"><stop offset=\"0\" stop-color=\"" << t.primary << "\" stop-opacity=\"0.3\"/><stop offset=\"1\" stop-color=\"" << t.primary << "\" stop-opacity=\"0\"/></radialGradient>"
    << "<filter id=\"tg\" x=\"-10%\" y=\"-60%\" width=\"120%\" height=\"220%\"><feGaussianBlur stdDeviation=\"9\"/></filter>\n"
    << "<clipPath id=\"hc\"><rect width=\"" << W << "\" height=\"" << H << "\" rx=\"10\"/></clipPath>\n"
    << "<linearGradient id=\"vig\" x1=\"0\" y1=\"0\" x2=\"0\" y2=\"1\"><stop offset=\"0.6\" stop-color=\"" << t.bg
    << "\" stop-opacity=\"0\"/><stop offset=\"1\" stop-color=\"" << t.bg << "\" stop-opacity=\"0.7\"/></linearGradient>\n</defs>\n";
  s << "<g clip-path=\"url(#hc)\">\n<rect width=\"" << W << "\" height=\"" << H << "\" fill=\"" << t.bg << "\"/>\n";
  if (bn.ok()) {
    s << "<image xlink:href=\"" << bn.uri << "\" x=\"0\" y=\"0\" width=\"" << f(bw) << "\" height=\"" << H
      << "\" preserveAspectRatio=\"xMinYMid slice\" mask=\"url(#bm)\"/>\n"
      << "<rect width=\"" << W << "\" height=\"" << H << "\" fill=\"url(#vig)\"/>\n";
  }
  s << "<rect width=\"" << W << "\" height=\"" << H << "\" fill=\"url(#leak)\"/>\n"
    << "<text x=\"" << f(tx) << "\" y=\"148\" font-family=\"" << esc(t.title_font) << "\" font-size=\"" << f(fs) << "\" font-weight=\"300\" letter-spacing=\"8\" fill=\"" << t.core << "\" opacity=\"0.22\" filter=\"url(#tg)\">" << esc(name) << "</text>\n";
  // title with crimson glitch echo
  s << "<g font-family=\"" << esc(t.title_font) << "\">\n"
    << "<text x=\"" << f(tx + 3) << "\" y=\"150\" font-size=\"" << f(fs) << "\" font-weight=\"300\" letter-spacing=\"8\" fill=\"" << t.accent
    << "\" opacity=\"0\">" << esc(name)
    << "<animate attributeName=\"opacity\" values=\"0;0;0.55;0;0.35;0;0\" keyTimes=\"0;0.9;0.915;0.93;0.945;0.96;1\" dur=\"" << f(9 / sp)
    << "s\" repeatCount=\"indefinite\"/></text>\n"
    << "<text x=\"" << f(tx) << "\" y=\"148\" font-size=\"" << f(fs) << "\" font-weight=\"300\" letter-spacing=\"8\" fill=\"" << t.fg
    << "\" opacity=\"0\">" << esc(name)
    << "<animate attributeName=\"opacity\" from=\"0\" to=\"1\" dur=\"1.2s\" fill=\"freeze\"/></text>\n</g>\n";
  s << "<rect x=\"" << f(tx) << "\" y=\"168\" width=\"90\" height=\"3\" fill=\"" << t.accent << "\"/>\n"
    << "<rect x=\"" << f(tx + 100) << "\" y=\"169\" width=\"" << f(W - 40 - tx - 100) << "\" height=\"1\" fill=\"" << t.primary
    << "\" opacity=\"0.45\"/>\n";
  if (!id.tagline.empty())
    s << "<text x=\"" << f(tx) << "\" y=\"212\" font-family=\"" << esc(t.title_font) << "\" font-size=\"26\" letter-spacing=\"2\" fill=\""
      << t.fg << "\" opacity=\"0.85\">" << esc(id.tagline) << "</text>\n";
  std::string st = upper(id.project) + (id.status.empty() ? "" : " // " + upper(id.status));
  s << "<circle cx=\"" << f(tx + 7) << "\" cy=\"254\" r=\"6\" fill=\"" << t.core << "\"><animate attributeName=\"opacity\" values=\"1;0.25;1\" dur=\""
    << f(2.4 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n"
    << "<text x=\"" << f(tx + 24) << "\" y=\"261\" font-family=\"" << esc(t.font) << "\" font-size=\"20\" letter-spacing=\"3\" fill=\""
    << t.core << "\">" << esc(st) << "</text>\n";
  // scan sweep + HUD brackets
  s << "<rect width=\"" << W << "\" height=\"2\" fill=\"" << t.core << "\" opacity=\"0.07\"><animateTransform attributeName=\"transform\" type=\"translate\" "
    << "values=\"0 -4;0 " << H << "\" dur=\"" << f(9 / sp) << "s\" repeatCount=\"indefinite\"/></rect>\n";
  s << "<g fill=\"none\" stroke=\"" << t.primary << "\" stroke-width=\"2\" opacity=\"0.8\">"
    << "<path d=\"M" << W - 40 << " 20 h20 v20\"/><path d=\"M" << W - 20 << " " << H - 40 << " v20 h-20\"/>"
    << "<path d=\"M20 " << H - 40 << " v20 h20\"/><path d=\"M20 40 v-20 h20\"/></g>\n";
  s << "</g>\n<rect x=\"0.5\" y=\"0.5\" width=\"" << W - 1 << "\" height=\"" << H - 1 << "\" rx=\"10\" fill=\"none\" stroke=\"" << t.primary
    << "\" stroke-opacity=\"0.5\"/>\n</svg>\n";
  return s.str();
}

// ---------- avatar frame ----------
inline std::string avatar_svg(const Theme& t, const Options& o, const Identity& id) {
  double sp = clampSpeed(o.speed);
  Img im = load_image(id.pfp_path);
  std::ostringstream s;
  s << head(240, 240, "Profile picture");
  s << "<defs><clipPath id=\"av\"><circle cx=\"120\" cy=\"120\" r=\"98\"/></clipPath><filter id=\"ag\" x=\"-30%\" y=\"-30%\" width=\"160%\" height=\"160%\"><feGaussianBlur stdDeviation=\"6\"/></filter></defs>\n"
    << "<circle cx=\"120\" cy=\"120\" r=\"106\" fill=\"none\" stroke=\"" << t.primary << "\" stroke-width=\"8\" opacity=\"0.45\" filter=\"url(#ag)\"/>\n"
    << "<circle cx=\"120\" cy=\"120\" r=\"100\" fill=\"" << t.bg << "\"/>\n";
  if (im.ok())
    s << "<image xlink:href=\"" << im.uri << "\" x=\"22\" y=\"22\" width=\"196\" height=\"196\" preserveAspectRatio=\"xMidYMid slice\" clip-path=\"url(#av)\"/>\n";
  s << "<g fill=\"none\"><circle cx=\"120\" cy=\"120\" r=\"104\" stroke=\"" << t.primary << "\" stroke-width=\"2\" stroke-opacity=\"0.8\"/>\n"
    << "<circle cx=\"120\" cy=\"120\" r=\"112\" stroke=\"" << t.core << "\" stroke-width=\"3\" stroke-dasharray=\"60 644\" stroke-linecap=\"round\">"
    << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"0 120 120\" to=\"360 120 120\" dur=\"" << f(14 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n"
    << "<circle cx=\"120\" cy=\"120\" r=\"112\" stroke=\"" << t.accent << "\" stroke-width=\"3\" stroke-dasharray=\"24 680\" stroke-linecap=\"round\">"
    << "<animateTransform attributeName=\"transform\" type=\"rotate\" from=\"360 120 120\" to=\"0 120 120\" dur=\"" << f(22 / sp) << "s\" repeatCount=\"indefinite\"/></circle>\n"
    << "<circle cx=\"120\" cy=\"120\" r=\"117\" stroke=\"" << t.primary << "\" stroke-opacity=\"0.35\" stroke-dasharray=\"2 7\"/></g>\n</svg>\n";
  return s.str();
}

// ---------- footer ----------
inline std::string footer_svg(const Theme& t, const Options& o, const Identity& id) {
  double sp = clampSpeed(o.speed);
  const int W = 1000, H = 90, K = 24;
  const double pw = 64.0;  // width of one 8-char pattern
  std::string pat, name = id.name.empty() ? "IGRIS" : id.name;
  for (int i = 0; i < K; ++i) pat += "-=+*+=-:";
  std::ostringstream s;
  s << head(W, H, "Profile footer");
  s << "<defs><linearGradient id=\"sw\"><stop offset=\"0\" stop-color=\"" << t.core << "\" stop-opacity=\"0\"/><stop offset=\"0.5\" stop-color=\""
    << t.core << "\"/><stop offset=\"1\" stop-color=\"" << t.core << "\" stop-opacity=\"0\"/></linearGradient>\n"
    << "<clipPath id=\"fc\"><rect y=\"58\" width=\"" << W << "\" height=\"26\"/></clipPath></defs>\n"
    << "<rect width=\"" << W << "\" height=\"" << H << "\" fill=\"" << t.bg << "\"/>\n"
    << "<rect x=\"20\" y=\"22\" width=\"" << W - 40 << "\" height=\"1\" fill=\"" << t.primary << "\" opacity=\"0.5\"/>\n"
    << "<rect x=\"-200\" y=\"21\" width=\"200\" height=\"3\" fill=\"url(#sw)\"><animateTransform attributeName=\"transform\" type=\"translate\" values=\"0 0;1200 0\" dur=\""
    << f(6 / sp) << "s\" repeatCount=\"indefinite\"/></rect>\n"
    << "<g font-family=\"" << esc(t.font) << "\" fill=\"" << t.fg << "\">\n"
    << "<text x=\"20\" y=\"50\" font-size=\"18\" letter-spacing=\"4\" opacity=\"0.85\">" << esc(name) << "</text>\n";
  if (!id.github.empty())
    s << "<text x=\"" << W - 20 << "\" y=\"50\" text-anchor=\"end\" font-size=\"18\" fill=\"" << t.core << "\" opacity=\"0.85\">" << esc(id.github) << "</text>\n";
  s << "</g>\n<g clip-path=\"url(#fc)\"><text x=\"0\" y=\"76\" font-family=\"" << esc(t.font) << "\" font-size=\"12\" fill=\"" << t.primary
    << "\" opacity=\"0.4\" xml:space=\"preserve\" textLength=\"" << f(K * pw) << "\" lengthAdjust=\"spacing\">" << pat
    << "<animateTransform attributeName=\"transform\" type=\"translate\" values=\"0 0;-" << f(pw) << " 0\" dur=\"" << f(3 / sp)
    << "s\" repeatCount=\"indefinite\"/></text></g>\n</svg>\n";
  return s.str();
}

}}  // namespace igris::design
