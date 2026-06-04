
#include <pwm.h>
#include <gtest/gtest.h>


TEST(test_pass, invalid_pass_length5) {
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("Aa9zx"));
}

TEST(test_pass, valid_pass_length6) {
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Aa9za1"));
}

TEST(test_pass, invvalid_pass_with_two_punct) {
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("Aa9za1!!"));
}

TEST(test_pass, blacklisted_pass1) {
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("A123zad!"));
}

TEST(test_pass, valid_pass_length12) {
  // exactly 12 chars, at the maximum boundary
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Aa9za1bcDE34"));
}

TEST(test_pass, too_long_13) {
  // 13 chars, above maximum
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("Aa9za1bcDE345"));
}

TEST(test_pass, no_lowercase) {
  // missing lowercase letter
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("AA9ZX1AA"));
}

TEST(test_pass, no_uppercase) {
  // missing uppercase letter
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("aa9zx1aa"));
}

TEST(test_pass, no_digit) {
  // missing digit
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("AaZzXxYy"));
}

TEST(test_pass, invalid_char_in_password) {
  // '#' is not an allowed character
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("Aa9z#1bc"));
}

TEST(test_pass, valid_with_one_punct) {
  // single punctuation is allowed
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Aa9za1!"));
}

TEST(test_pass, valid_with_each_punct_type) {
  // each valid punctuation character
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Aa9za1."));
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Aa9za1,"));
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Aa9za1:"));
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Aa9za1?"));
}

TEST(test_pass, blacklisted_321) {
  // contains blacklisted sequence "321"
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("A321zadB1"));
}

TEST(test_pass, blacklisted_abc) {
  // contains blacklisted sequence "abc"
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("AabcZad1!"));
}

TEST(test_pass, blacklisted_pass_word) {
  // contains blacklisted sequence "pass"
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("ApassZ1!"));
}

TEST(test_pass, blacklisted_case_insensitive) {
  // blacklist check is case-insensitive
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("AABC1zaXY"));
}

TEST(test_pass, fully_valid_password) {
  ASSERT_EQ(PWM_OK, pwm_is_valid_password("Hello1."));
}

TEST(test_pass, invalid_char_above_z) {
  // '{' is ASCII 123: >= 'a' (97) but > 'z' (122), covers both the
  // c <= 'z' false branch and the c <= 'Z' false branch in the char loop
  ASSERT_EQ(PWM_INVALID_PASSWORD, pwm_is_valid_password("Aa9za1{"));
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
