Build:
  make clean
  make

Run the default tests:
  make test

Run the removal checkpoint:
  make checkpoint

Run the speed test:
  make speed-test

IMPORTANT TEST-FORMAT NOTE:
  RedBlackTree.cpp currently formats adjacent traversal tokens with ONE
  separating space. This matches the Part 1 assertion:
      " B30 R15 "

  The included RemoveCheckpointTests.cpp contains several assertions that
  expect TWO spaces between tokens, for example:
      " B40  R23 "
  These expectations conflict with the Part 1 assertion above. As a result,
  the included checkpoint may fail on traversal-string spacing even when the
  tree structure is correct. Do not change the implementation back to double
  spaces just to satisfy this checkpoint without checking the exact Part 1
  test expectations used by your instructor.

The package has not been verified against the complete instructor test suite.
Run the full Part 1 tests, comprehensive Part 2 tests, and Valgrind before
submitting. A successful checkpoint alone is not proof that all tests pass.

Valgrind example (if installed):
  valgrind --leak-check=full --show-leak-kinds=all ./rbt-tests
