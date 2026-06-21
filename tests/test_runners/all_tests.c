#include "unity_fixture.h"

static void RunAllTests(void) {
    RUN_TEST_GROUP(chord);
    RUN_TEST_GROUP(dsp);
}

int main(int argc, const char *argv[]) {
    return UnityMain(argc, argv, RunAllTests);
}