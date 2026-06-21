#include "unity.h"
#include "unity_fixture.h"

TEST_GROUP_RUNNER(chord) {
    RUN_TEST_CASE(chord, test_detect_chord);
    RUN_TEST_CASE(chord, test_detect_chord_null_not_found);
    RUN_TEST_CASE(chord, test_detect_chord_in_noisy_signal);
}