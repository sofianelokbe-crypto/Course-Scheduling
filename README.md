# Course Scheduling — Assignment 1

**Student:** Sofian Elokby (סופיאן אלעוקבי).

**Team:** Individual work. Approval for individual submission is pending.

## Files

- `CourseScheduling/Course.h`: Course record.
- `CourseScheduling/Algorithms.h`: Algorithm declarations.
- `CourseScheduling/Algorithms.cpp`: Merge Sort, COUNT, ROOMS, ENROLLMENTS and independent exhaustive solvers.
- `CourseScheduling/main.cpp`: Input and output.
- `CourseSchedulingTests/tests.cpp`: Automated tests.
- `CourseSchedulingTests/doctest.h`: doctest 2.5.0.
- `CourseScheduling/testdata/`: Three input/output fixtures.

## Build and Run

### Windows — Visual Studio 2026

Open `CourseScheduling.slnx`.

1. Set `CourseScheduling` as the startup project.
2. Build and run using Ctrl+F5.
3. Set `CourseSchedulingTests` as the startup project.
4. Build and run using Ctrl+F5.

Environment: MSVC v145, x64.

### Linux — GCC 14.2.0

Run the following commands from the repository root:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic CourseScheduling/main.cpp CourseScheduling/Algorithms.cpp -o courses

g++ -std=c++17 -Wall -Wextra -pedantic -ICourseScheduling CourseSchedulingTests/tests.cpp CourseScheduling/Algorithms.cpp -o tests

./tests
```

### Input/Output Redirection

```bash
./courses < CourseScheduling/testdata/sample.in > actual.out

diff -u CourseScheduling/testdata/sample.out actual.out
```

## Verification

- Test cases: 12/12 passed.
- Assertions: 770/770 passed.
- Failed tests: 0.
- Skipped tests: 0.
- Exit code: 0.
- Testing framework: doctest 2.5.0.
- Automated tests passed on Linux and Windows using Visual Studio.
- All three supplied output fixtures matched on Linux.

Tests cover exhaustive comparisons, scheduling legality, tie-breaking, edge cases and the nonadjacent predecessor regression.

No random inputs are used.