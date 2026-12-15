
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

// Validate membership, unchanged fields, uniqueness and chronological order.
static void checkSelection(const std::vector<Course>& input,
    const std::vector<Course>& result) {
    for (std::size_t i = 0; i < result.size(); ++i) {
        const auto& c = result[i];
        std::size_t matches = 0;
        for (const auto& original : input) {
            if (c.id == original.id) {
                ++matches;
                CHECK(c.start == original.start);
                CHECK(c.finish == original.finish);
                CHECK(c.enrollments == original.enrollments);
            }
        }
        CHECK(matches == 1);
        for (std::size_t j = 0; j < i; ++j) {
            CHECK(c.id != result[j].id);
            CHECK(result[j].finish <= c.start);
        }
    }
}

static void checkAll(const std::vector<Course>& input) {
    auto sorted = input;
    mergeSort(sorted);
    REQUIRE(sorted.size() == input.size());
    for (std::size_t i = 0; i < sorted.size(); ++i) {
        std::size_t matches = 0;
        for (const auto& c : input)
            if (c.id == sorted[i].id && c.start == sorted[i].start &&
                c.finish == sorted[i].finish && c.enrollments == sorted[i].enrollments)
                ++matches;
        CHECK(matches == 1);
        for (std::size_t j = 0; j < i; ++j) CHECK(sorted[j].id != sorted[i].id);
        if (i) {
            const auto& a = sorted[i-1]; const auto& b = sorted[i];
            CHECK((a.finish < b.finish || (a.finish == b.finish &&
                (a.start < b.start || (a.start == b.start && a.id < b.id)))));
        }
    }
    auto count = selectCourses(sorted);
    auto dp = selectCoursesDP(sorted);
    auto rooms = allocateClassrooms(input);
    checkSelection(input, count);
    checkSelection(input, dp);
    long long total = 0;
    for (const auto& c : dp) total += c.enrollments;
    for (const auto& room : rooms) {
        CHECK_FALSE(room.empty());
        checkSelection(input, room);
    }
    for (const auto& c : input) {
        std::size_t occurrences = 0;
        for (const auto& room : rooms)
            for (const auto& assigned : room) if (assigned.id == c.id) ++occurrences;
        CHECK(occurrences == 1);
    }
    if (input.size() <= 5) {
        CHECK(count.size() == optimalCountExhaustive(input));
        CHECK(rooms.size() == minClassroomsExhaustive(input));
        CHECK(total == optimalEnrollmentsExhaustive(input));
    }
}

TEST_CASE("Nonadjacent compatible predecessor regression") {
    std::vector<Course> input{{"A",540,600,30},{"B",550,630,20},{"C",600,660,40}};
    checkAll(input);
    mergeSort(input);
    auto result = selectCoursesDP(input);
    REQUIRE(result.size() == 2);
    CHECK(result[0].id == "A");
    CHECK(result[1].id == "C");
    CHECK(result[0].enrollments + result[1].enrollments == 70);
}

TEST_CASE("Independent legality and exhaustive checks across fixtures") {
    const std::vector<std::vector<Course>> fixtures{
        {}, {{"A",540,600,10}},
        {{"A",540,600,4},{"B",600,660,4},{"C",540,660,11}},
        {{"A",100,200,5},{"B",200,300,10},{"C",300,400,15}},
        {{"A",100,300,5},{"B",150,350,20},{"C",200,400,10}},
        {{"B",100,200,5},{"A",100,200,5},{"C",200,300,2}},
        {{"C",300,400,10},{"A",100,200,5},{"B",200,300,8}},
        {{"A",100,250,10},{"B",150,200,8},{"C",200,300,12},{"D",250,350,20},{"E",350,400,5}},
        {{"A",100,200,10},{"B",150,250,20},{"C",200,300,15},{"D",250,350,25},{"E",300,400,30},{"F",350,450,12}},
        {{"A",100,200,5},{"B",100,150,7},{"C",120,200,9}},
        {{"A",100,200,5},{"B",110,150,7},{"C",200,300,9}},
        {{"A",100,200,5},{"B",110,200,7},{"C",200,300,9}}
    };
    for (const auto& input : fixtures) checkAll(input);
}

TEST_CASE("Room reuse chooses earliest finish then lowest room number") {
    std::vector<Course> input{{"A",100,200,5},{"B",110,150,7},{"C",200,300,9}};
    auto rooms = allocateClassrooms(input);
    REQUIRE(rooms.size() == 2);
    REQUIRE(rooms[1].size() == 2);
    CHECK(rooms[1][1].id == "C");
    input[1].finish = 200;
    rooms = allocateClassrooms(input);
    REQUIRE(rooms.size() == 2);
    REQUIRE(rooms[0].size() == 2);
    CHECK(rooms[0][1].id == "C");
}
