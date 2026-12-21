// usage: contrib <contributions.json> <outdir>
// Reads GitHub GraphQL contribution JSON and writes the three contribution SVGs.
// If the data is missing or unusable it writes neutral "syncing" placeholders instead (never fake data).
#include <fstream>
#include <iostream>
#include "activity.hpp"
using namespace igris::activity;
static void put(const std::string& p, const std::string& c) { std::ofstream(p, std::ios::binary) << c; std::cout << p << " " << c.size() << " bytes\n"; }
int main(int argc, char** argv) {
  if (argc < 3) { std::cerr << "usage: contrib <json> <outdir>\n"; return 1; }
  std::string out = argv[2];
  igris::anim::Theme t; igris::anim::Options o;
  std::ifstream in(argv[1], std::ios::binary);
  std::string js((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  Data d = parse(js);
  if (!d.ok()) {
    std::cerr << "no usable contribution data in " << argv[1] << " - writing placeholders\n";
    put(out + "/contrib-skyline.svg", placeholder_svg(t, 1000, 250, "CONTRIBUTION SKYLINE"));
    put(out + "/contrib-activity.svg", placeholder_svg(t, 1000, 276, "CONTRIBUTION ACTIVITY"));
    put(out + "/contrib-trace.svg", placeholder_svg(t, 1000, 186, "ACTIVITY TRACE"));
    return 2;
  }
  Stats st = stats(d);
  put(out + "/contrib-skyline.svg", skyline_svg(t, o, d, st));
  put(out + "/contrib-activity.svg", activity_svg(t, o, d, st));
  put(out + "/contrib-trace.svg", trace_svg(t, o, d, st));
  return 0;
}
