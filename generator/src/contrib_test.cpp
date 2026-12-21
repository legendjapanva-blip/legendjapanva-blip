#include <cassert>
#include <iostream>
#include "activity.hpp"
using namespace igris::activity;
int main() {
  // 14 days starting Wednesday(3); counts: 0,1,2,0,5,0,0, 3,3,3,0,0,1,1  (spacing variants on purpose)
  int c[14] = {0, 1, 2, 0, 5, 0, 0, 3, 3, 3, 0, 0, 1, 1};
  std::string j = "{\"data\":{\"user\":{\"contributionsCollection\":{\"totalCommitContributions\":12,\"totalIssueContributions\":1,\"totalPullRequestContributions\":2,\"totalRepositoryContributions\":3,"
                  "\"contributionCalendar\":{\"totalContributions\":19,\"weeks\":[";
  for (int i = 0; i < 14; ++i) {
    char b[160]; std::snprintf(b, sizeof b, "%s{\"contributionCount\": %d, \"date\":\"2026-03-%02d\",\"weekday\":%d}", i ? "," : "", c[i], i + 1, (3 + i) % 7);
    j += b;
  }
  j += "]}}}}}";
  Data d = parse(j);
  assert(d.ok() && d.days.size() == 14 && d.total == 19 && d.commits == 12 && d.prs == 2 && d.issues == 1 && d.repos == 3);
  assert(d.days[0].weekday == 3 && d.days[4].count == 5 && d.days[13].date == "2026-03-14");
  Stats s = stats(d);
  assert(s.total == 19 && s.longest == 3 && s.cur == 2 && s.active == 8 && s.peak > 0 && s.maxc == 5);
  igris::anim::Theme t; igris::anim::Options o;
  assert(!skyline_svg(t, o, d, s).empty() && !activity_svg(t, o, d, s).empty() && !trace_svg(t, o, d, s).empty());
  // all-zero year must not crash or divide by zero
  std::string z = "{\"contributionCalendar\":{\"totalContributions\":0,\"weeks\":[";
  for (int i = 0; i < 20; ++i) { char b[120]; std::snprintf(b, sizeof b, "%s{\"contributionCount\":0,\"date\":\"2026-04-%02d\",\"weekday\":%d}", i ? "," : "", i + 1, i % 7); z += b; }
  z += "]}}";
  Data dz = parse(z); Stats sz = stats(dz);
  assert(dz.ok() && sz.total == 0 && sz.cur == 0 && sz.longest == 0);
  assert(!skyline_svg(t, o, dz, sz).empty() && !activity_svg(t, o, dz, sz).empty() && !trace_svg(t, o, dz, sz).empty());
  // garbage / empty input -> not ok
  assert(!parse("").ok() && !parse("{\"errors\":[{\"message\":\"x\"}]}").ok());
  assert(thousands(1234567) == "1,234,567" && thousands(12) == "12");
  std::cout << "all activity tests passed\n";
}
