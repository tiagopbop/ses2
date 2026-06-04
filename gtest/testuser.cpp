
#include <pwm.h>
#include <gtest/gtest.h>


TEST(test_user, short_length) {
  ASSERT_EQ(PWM_INVALID_USER_ID, pwm_is_valid_user("rui"));
}

TEST(test_user, invalid_char) {
  ASSERT_EQ(PWM_INVALID_USER_ID, pwm_is_valid_user("@rui"));
}

TEST(test_user, valid_user) {
  ASSERT_EQ(PWM_OK, pwm_is_valid_user("ruiruiruir"));
}

TEST(test_user, valid_user2) {
  ASSERT_EQ(PWM_OK, pwm_is_valid_user("ruiruirui"));
}

TEST(test_user, min_length_valid) {
  // exactly 4 chars, at the minimum boundary
  ASSERT_EQ(PWM_OK, pwm_is_valid_user("ruiz"));
}

TEST(test_user, too_long) {
  // 11 chars, above maximum
  ASSERT_EQ(PWM_INVALID_USER_ID, pwm_is_valid_user("ruiruiruiru"));
}

TEST(test_user, invalid_char_digit) {
  // digits not allowed
  ASSERT_EQ(PWM_INVALID_USER_ID, pwm_is_valid_user("rui1"));
}

TEST(test_user, invalid_char_uppercase) {
  // uppercase not allowed
  ASSERT_EQ(PWM_INVALID_USER_ID, pwm_is_valid_user("Ruiz"));
}

TEST(test_user, invalid_char_in_middle) {
  // invalid char in the middle
  ASSERT_EQ(PWM_INVALID_USER_ID, pwm_is_valid_user("ru!z"));
}

TEST(test_user, letter_z_valid) {
  // 'z' must be accepted
  ASSERT_EQ(PWM_OK, pwm_is_valid_user("ruiz"));
}

TEST(test_user, all_z_valid) {
  // all 'z' username
  ASSERT_EQ(PWM_OK, pwm_is_valid_user("zzzz"));
}

TEST(test_user, invalid_char_above_z) {
  // '{' is ASCII 123: >= 'a' but > 'z', not caught by < 'a' check
  ASSERT_EQ(PWM_INVALID_USER_ID, pwm_is_valid_user("ru{z"));
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
