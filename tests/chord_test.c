#include "core/chord.h"
#include "unity.h"
#include "unity_fixture.h"
#include <stdio.h>
#include <string.h>

TEST_GROUP(chord);

TEST_SETUP(chord) {}
TEST_TEAR_DOWN(chord) {}

void test_chord_case(const char *expected, int pcs[], int n) {
    float chroma[12] = {0};

    for (int i = 0; i < n; i++)
        chroma[pcs[i]] = 1.0f;

    Chord c = detect_chord(chroma);
    TEST_ASSERT_TRUE(c.found);

    char result[32];
    snprintf(result, sizeof(result), "%s%s", c.root_name, c.quality);

    TEST_ASSERT_EQUAL_STRING(expected, result);
}

TEST(chord, test_detect_chord_in_noisy_signal) {

    float chroma[12] = {0.9f, 0.05f, 0.2f, 0.1f, 1.0f, 0.01f,
                        0.2f, 0.8f,  0.2f, 0.3f, 0.2f, 0.1f};

    Chord c = detect_chord(chroma);
    TEST_ASSERT_TRUE(c.found);
    char result[32];

    snprintf(result, sizeof(result), "%s%s", c.root_name, c.quality);
    TEST_ASSERT_EQUAL_STRING("C", result);
}

TEST(chord, test_detect_chord) {

    int c_maj[] = {0, 4, 7};
    test_chord_case("C", c_maj, 3);

    int d_min7[] = {2, 5, 9, 0};
    test_chord_case("Dmin7", d_min7, 4);

    int g_dom7[] = {7, 11, 2, 5};
    test_chord_case("G7", g_dom7, 4);
}

TEST(chord, test_detect_chord_null_not_found) {
    float chroma[12] = {0};
    Chord c          = detect_chord(chroma);
    TEST_ASSERT_FALSE(c.found);
}

// static void test_chord_helper(const char *label, int pcs[], int n) {
//     float chroma[12] = {0};
//     for (int i = 0; i < n; i++) {
//         chroma[pcs[i]] = 1.0f;
//     }
//     Chord c = detect_chord(chroma);
//     if (c.found) {
//         printf("%-12s -> %s %s\n", label, c.root_name, c.quality);
//     } else {
//         printf("%-12s -> no match\n", label);
//     }
// }

// int main(void) {
//     int c_maj[] = {0, 4, 7};
//     test_chord_helper("C major", c_maj, 3);
//     int g_maj[] = {7, 11, 2};
//     test_chord_helper("G major", g_maj, 3);
//     int a_min[] = {9, 0, 4};
//     test_chord_helper("A minor", a_min, 3);
//     int b_dim[] = {11, 2, 5};
//     test_chord_helper("B dim", b_dim, 3);
//     int c_maj7[] = {0, 4, 7, 11};
//     test_chord_helper("C maj7", c_maj7, 4);
//     int d_min7[] = {2, 5, 9, 0};
//     test_chord_helper("D min7", d_min7, 4);
//     int g_dom7[] = {7, 11, 2, 5};
//     test_chord_helper("G7", g_dom7, 4);
//     int silence[]  = {0};
//     float zero[12] = {0};
//     Chord c        = detect_chord(zero);
//     printf("%-12s -> %s\n", "silence",
//            c.found ? "match (not correct)" : "no match (correct)");
//     return 0;
// }
