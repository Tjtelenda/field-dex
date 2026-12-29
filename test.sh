set -eu
export UBSAN_OPTIONS=halt_on_error=1
cd "$(dirname "$0")"
cc -fsanitize=address,undefined -g -O1 test.c -o test
./test
cc -O2 -fsanitize=address,undefined acoustic_test.c -o acoustic_test
./acoustic_test
cc -O1 -fsanitize=address,undefined signature_test.c -o signature_test
./signature_test
cc -O1 -g -fsanitize=address,undefined research_test.c -o research_test
./research_test
