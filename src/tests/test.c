#include "test.h"

int main(void) {
  int number_failed = 0;

  Suite* truncate = truncate_suite();
  Suite* round = round_suite();
  Suite* floor = floor_suite();
  Suite* negate = negate_suite();
  Suite* compare = compare_suite();
  Suite* converters = converters_suite();
  Suite* add = add_suite();
  Suite* sub = sub_suite();
  Suite* mul = mul_suite();
  Suite* div = div_suite();

  SRunner* sr = srunner_create(negate);
  srunner_add_suite(sr, round);
  srunner_add_suite(sr, floor);
  srunner_add_suite(sr, truncate);
  srunner_add_suite(sr, compare);
  srunner_add_suite(sr, converters);
  srunner_add_suite(sr, add);
  srunner_add_suite(sr, sub);
  srunner_add_suite(sr, mul);
  srunner_add_suite(sr, div);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? 0 : 1;
}
