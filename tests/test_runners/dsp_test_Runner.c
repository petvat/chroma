#include "unity.h"
#include "unity_fixture.h"

TEST_GROUP_RUNNER(dsp) {
    RUN_TEST_CASE(dsp, test_sine_wave_peaks_at_1);
    RUN_TEST_CASE(dsp, test_5sine);
}