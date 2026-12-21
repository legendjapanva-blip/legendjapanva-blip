// Dev tool: usage design_demo <project_root>. Phase 6 replaces the hard-coded values with profile.yml.
#include <fstream>
#include <iostream>
#include "design.hpp"
using namespace igris::design;
static void put(const std::string& p, const std::string& c) { std::ofstream(p, std::ios::binary) << c; std::cout << p << " " << c.size() << " bytes\n"; }
int main(int argc, char** argv) {
  std::string root = argc > 1 ? argv[1] : ".";
  Theme t; Options o; Identity id;
  id.tagline = "Building IGRIS"; id.status = "In development"; id.github = "github.com/legendjapanva-blip";
  id.banner_path = root + "/assets/banner.jpg"; id.pfp_path = root + "/assets/pfp.jpg";
  std::string g = root + "/assets/generated/";
  put(g + "header.svg", header_svg(t, o, id));
  put(g + "avatar.svg", avatar_svg(t, o, id));
  put(g + "footer.svg", footer_svg(t, o, id));
  // robustness: no images, no tagline
  Identity e; put("/tmp/header_empty.svg", header_svg(t, o, e)); put("/tmp/avatar_empty.svg", avatar_svg(t, o, e));
}
