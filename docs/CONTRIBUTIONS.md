# Contribution graphics

Three graphics are generated from your real GitHub contribution data:
- `contrib-skyline.svg`  3D skyline, one bar per day, with a moving light sweep
- `contrib-activity.svg` stat cards (total, streaks, active days) and a weekly activity wave
- `contrib-trace.svg`    a light travels the calendar and ignites your active days

## How they update
`.github/workflows/update-profile.yml` runs every 6 hours (and on demand), fetches your
contributions with the GitHub GraphQL API, builds the SVGs with the C++ generator, and commits them.

## First run
1. Repository -> Actions tab. If asked, enable workflows.
2. Open "Update contribution graphics" -> "Run workflow".
3. When it finishes, refresh your profile. Until then the three graphics show a
   "syncing contribution data" placeholder, never fake data.

## If the run fails
- Settings -> Actions -> General -> Workflow permissions: choose "Read and write permissions".
- Open the failed run and read the "Fetch contribution data" step. Send me that output.

## Private contributions (optional)
The default token only sees public contributions. To include private ones, create a classic
personal access token with `read:user`, add it as a repository secret named `PROFILE_TOKEN`.
Private activity then appears only as counts (no repository names).
