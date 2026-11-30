
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"

TEST_CASE("Empty input") {
    std::vector<Course> courses;

    CHECK(selectCourses(courses).empty());
    CHECK(allocateClassrooms(courses).empty());
    CHECK(selectCoursesDP(courses).empty());

    CHECK(optimalCountExhaustive(courses) == 0);
    CHECK(minClassroomsExhaustive(courses) == 0);
    CHECK(optimalEnrollmentsExhaustive(courses) == 0);
}

TEST_CASE("Single course") {
    std::vector<Course> courses = {
        {"A", 540, 600, 10}
    };

    mergeSort(courses);

    CHECK(selectCourses(courses).size() == 1);
    CHECK(allocateClassrooms(courses).size() == 1);
    CHECK(selectCoursesDP(courses).size() == 1);
}

TEST_CASE("Assignment example") {
    std::vector<Course> courses = {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };

    mergeSort(courses);

    auto count = selectCourses(courses);
    auto rooms = allocateClassrooms(courses);
    auto dp = selectCoursesDP(courses);

    CHECK(count.size() == 2);
    CHECK(rooms.size() == 2);

    REQUIRE(dp.size() == 1);
    CHECK(dp[0].enrollments == 11);

    CHECK(count.size() ==
        optimalCountExhaustive(courses));

    CHECK(rooms.size() ==
        minClassroomsExhaustive(courses));

    CHECK(dp[0].enrollments ==
        optimalEnrollmentsExhaustive(courses));
}

TEST_CASE("Touching courses") {
    std::vector<Course> courses = {
        {"A", 100, 200, 5},
        {"B", 200, 300, 10},
        {"C", 300, 400, 15}
    };

    mergeSort(courses);

    CHECK(selectCourses(courses).size() == 3);
    CHECK(allocateClassrooms(courses).size() == 1);
    CHECK(selectCoursesDP(courses).size() == 3);
}

TEST_CASE("All courses overlap") {
    std::vector<Course> courses = {
        {"A", 100, 300, 5},
        {"B", 150, 350, 20},
        {"C", 200, 400, 10}
    };

    mergeSort(courses);

    CHECK(selectCourses(courses).size() == 1);
    CHECK(allocateClassrooms(courses).size() == 3);

    auto dp = selectCoursesDP(courses);
    REQUIRE(dp.size() == 1);
    CHECK(dp[0].id == "B");
}

TEST_CASE("Identical times and tie breaking") {
    std::vector<Course> courses = {
        {"B", 100, 200, 5},
        {"A", 100, 200, 5},
        {"C", 200, 300, 2}
    };

    mergeSort(courses);

    CHECK(courses[0].id == "A");

    auto selected = selectCourses(courses);
    REQUIRE(selected.size() == 2);
    CHECK(selected[0].id == "A");

    auto rooms = allocateClassrooms(courses);
    REQUIRE(rooms.size() == 2);
    CHECK(rooms[0][0].id == "A");

    auto dp = selectCoursesDP(courses);
    REQUIRE(dp.size() == 2);
    CHECK(dp[0].id == "A");
}

TEST_CASE("Unsorted input") {
    std::vector<Course> courses = {
        {"C", 300, 400, 10},
        {"A", 100, 200, 5},
        {"B", 200, 300, 8}
    };

    mergeSort(courses);

    CHECK(courses[0].id == "A");
    CHECK(courses[1].id == "B");
    CHECK(courses[2].id == "C");

    CHECK(selectCourses(courses).size() == 3);
    CHECK(allocateClassrooms(courses).size() == 1);
}

TEST_CASE("Comparison with exhaustive algorithms") {
    std::vector<Course> courses = {
        {"A", 100, 250, 10},
        {"B", 150, 200, 8},
        {"C", 200, 300, 12},
        {"D", 250, 350, 20},
        {"E", 350, 400, 5}
    };

    mergeSort(courses);

    auto selected = selectCourses(courses);
    auto rooms = allocateClassrooms(courses);
    auto dp = selectCoursesDP(courses);

    long long total = 0;

    for (const auto& course : dp) {
        total += course.enrollments;
    }

    CHECK(selected.size() ==
        optimalCountExhaustive(courses));

    CHECK(rooms.size() ==
        minClassroomsExhaustive(courses));

    CHECK(total ==
        optimalEnrollmentsExhaustive(courses));
}

TEST_CASE("Schedule validity") {
    std::vector<Course> courses = {
        {"A", 100, 200, 10},
        {"B", 150, 250, 20},
        {"C", 200, 300, 15},
        {"D", 250, 350, 25},
        {"E", 300, 400, 30},
        {"F", 350, 450, 12}
    };

    mergeSort(courses);

    auto selected = selectCourses(courses);
    auto dp = selectCoursesDP(courses);
    auto rooms = allocateClassrooms(courses);

    for (size_t i = 1; i < selected.size(); ++i) {
        CHECK(selected[i].start >=
            selected[i - 1].finish);
    }

    for (size_t i = 1; i < dp.size(); ++i) {
        CHECK(dp[i].start >= dp[i - 1].finish);
    }

    size_t assigned = 0;

    for (const auto& room : rooms) {
        assigned += room.size();

        for (size_t i = 1; i < room.size(); ++i) {
            CHECK(room[i].start >=
                room[i - 1].finish);
        }
    }

    CHECK(assigned == courses.size());

    for (const auto& course : courses) {
        int occurrences = 0;

        for (const auto& room : rooms) {
            for (const auto& c : room) {
                if (c.id == course.id) {
                    ++occurrences;
                    CHECK(c.start == course.start);
                    CHECK(c.finish == course.finish);
                    CHECK(c.enrollments ==
                        course.enrollments);
                }
            }
        }

        CHECK(occurrences == 1);
    }
}
