#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p private
cp dist/field.bin .
export UBSAN_OPTIONS=halt_on_error=1
for t in team_test favorites_test habitat_test walklink/trail_test practice_test quick_test nav_test context_test reward_view_test tour_test find_test voice_lab_test preferences_test legend_test keeper_test rank_test decor_test honors_test idle_visit_test league_test walklink/bonus_test outdoors_test school_test reel_test tide_test game_checks control_test walklink/train_test walklink/pc_test garden_audio_test park_menu_test story_test lab_test reset_test reader_test profile_test home_xp_test inspect_test raised_test partner_test pc_test pc_ui_test growth_test; do
 echo "$t"
 cc -O1 -fsanitize=address,undefined "$t.c" -o private/check
 private/check
done
bash test.sh
if [ -n "${IDF_PATH:-}" ]; then bash walklink/host_test.sh; fi
cc -O1 -fsanitize=address,undefined packed_test.c -lz -o private/packed && private/packed
