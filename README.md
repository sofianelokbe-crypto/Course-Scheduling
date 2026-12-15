# Course Scheduling — Assignment 1

Team: Sofian Elokby (סופיאן אלעוקבי). Additional team members: pending confirmation.

## Files
- `CourseScheduling/Course.h`: course record.
- `CourseScheduling/Algorithms.h` and `Algorithms.cpp`: merge sort, COUNT, ROOMS, ENROLLMENTS and independent exhaustive solvers.
- `CourseScheduling/main.cpp`: input and output.
- `CourseSchedulingTests/tests.cpp`: automated tests; `doctest.h`: doctest 2.5.0 (bundled dependency).
- `CourseScheduling/testdata/`: three input/output fixtures.

## Build and run
Open `CourseScheduling.slnx` in Visual Studio 2026 (original environment: MSVC v145, x64). Build and run each startup project separately. The updated version was verified using GCC 14.2.0 on Linux, from the repository root:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic CourseScheduling/main.cpp CourseScheduling/Algorithms.cpp -o courses
g++ -std=c++17 -Wall -Wextra -pedantic -ICourseScheduling CourseSchedulingTests/tests.cpp CourseScheduling/Algorithms.cpp -o tests
./tests
./courses < CourseScheduling/testdata/sample.in > actual.out
diff -u CourseScheduling/testdata/sample.out actual.out
```

On Windows Command Prompt with g++, use the same build commands with `.exe` output names, then `tests.exe` and `courses.exe < CourseScheduling\testdata\sample.in > actual.out`. These Windows command-line variants have not been tested here.

## Verification
12 test cases, 770 assertions, zero failures. All three supplied output fixtures matched exactly on Linux. Tests cover small inputs against all three exhaustive solvers, legality for larger inputs, tie-breaking and a nonadjacent predecessor regression. No random inputs are used.
