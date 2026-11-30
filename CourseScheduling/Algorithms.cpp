
#include "Algorithms.h"

// Compare courses according to the required order.
static bool comesBefore(const Course& a,
    const Course& b,
    bool byStart) {
    if (byStart) {
        if (a.start != b.start)
            return a.start < b.start;

        if (a.finish != b.finish)
            return a.finish < b.finish;
    }
    else {
        if (a.finish != b.finish)
            return a.finish < b.finish;

        if (a.start != b.start)
            return a.start < b.start;
    }

    return a.id < b.id;
}

// Merge two sorted parts.
static void merge(std::vector<Course>& courses,
    int left, int mid, int right,
    bool byStart) {

    std::vector<Course> L(
        courses.begin() + left,
        courses.begin() + mid + 1);

    std::vector<Course> R(
        courses.begin() + mid + 1,
        courses.begin() + right + 1);

    std::size_t i = 0, j = 0;
    int k = left;

    while (i < L.size() && j < R.size()) {
        if (!comesBefore(R[j], L[i], byStart))
            courses[k++] = L[i++];
        else
            courses[k++] = R[j++];
    }

    while (i < L.size())
        courses[k++] = L[i++];

    while (j < R.size())
        courses[k++] = R[j++];
}

// Recursive merge sort.
static void mergeSortHelper(
    std::vector<Course>& courses,
    int left, int right, bool byStart) {

    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSortHelper(courses, left, mid, byStart);
    mergeSortHelper(courses, mid + 1, right, byStart);

    merge(courses, left, mid, right, byStart);
}

// Sort courses by finish time.
void mergeSort(std::vector<Course>& courses) {
    if (!courses.empty()) {
        mergeSortHelper(
            courses, 0,
            static_cast<int>(courses.size()) - 1,
            false);
    }
}

std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses) {

    std::vector<Course> selected;

    for (const Course& course : sortedCourses) {

        if (selected.empty() ||
            course.start >= selected.back().finish) {

            selected.push_back(course);
        }
    }

    return selected;
}

std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses) {

    std::vector<Course> sorted = courses;

    if (!sorted.empty()) {
        mergeSortHelper(
            sorted, 0,
            static_cast<int>(sorted.size()) - 1,
            true);
    }

    std::vector<std::vector<Course>> rooms;

    for (const Course& course : sorted) {

        int bestRoom = -1;

        for (std::size_t i = 0; i < rooms.size(); i++) {

            if (rooms[i].back().finish <= course.start) {

                if (bestRoom == -1 ||
                    rooms[i].back().finish <
                    rooms[bestRoom].back().finish) {

                    bestRoom = static_cast<int>(i);
                }
            }
        }

        if (bestRoom == -1) {
            rooms.push_back({ course });
        }
        else {
            rooms[bestRoom].push_back(course);
        }
    }

    return rooms;
}

std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses) {

    int n = static_cast<int>(sortedCourses.size());

    std::vector<int> p(n, -1);
    std::vector<long long> dp(n + 1, 0);

    // Find the last compatible course.
    for (int j = 0; j < n; j++) {
        for (int i = j - 1; i >= 0; i--) {
            if (sortedCourses[i].finish <=
                sortedCourses[j].start) {

                p[j] = i;
                break;
            }
        }
    }

    // Fill the DP table.
    for (int j = 0; j < n; j++) {

        long long include =
            sortedCourses[j].enrollments + dp[p[j] + 1];

        long long exclude = dp[j];

        dp[j + 1] = (include > exclude)
            ? include : exclude;
    }

    // Reconstruct the selected courses.
    std::vector<Course> selected;

    int j = n - 1;

    while (j >= 0) {

        long long include =
            sortedCourses[j].enrollments + dp[p[j] + 1];

        if (include > dp[j]) {
            selected.push_back(sortedCourses[j]);
            j = p[j];
        }
        else {
            j--;
        }
    }

    // Restore chronological order.
    return std::vector<Course>(
        selected.rbegin(), selected.rend());
}

// Check whether two courses overlap.
static bool overlaps(const Course& a, const Course& b) {
    return a.start < b.finish &&
        b.start < a.finish;
}

// Check whether a subset is valid.
static bool validSubset(
    const std::vector<Course>& courses,
    std::size_t mask) {

    for (std::size_t i = 0; i < courses.size(); i++) {
        if (!(mask & (std::size_t(1) << i)))
            continue;

        for (std::size_t j = i + 1;
            j < courses.size(); j++) {

            if ((mask & (std::size_t(1) << j)) &&
                overlaps(courses[i], courses[j])) {
                return false;
            }
        }
    }

    return true;
}

// Exhaustive COUNT.
std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses) {

    std::size_t best = 0;
    std::size_t limit = std::size_t(1) << courses.size();

    for (std::size_t mask = 0; mask < limit; mask++) {

        if (!validSubset(courses, mask))
            continue;

        std::size_t count = 0;

        for (std::size_t i = 0; i < courses.size(); i++) {
            if (mask & (std::size_t(1) << i))
                count++;
        }

        if (count > best)
            best = count;
    }

    return best;
}

// Exhaustive ENROLLMENTS.
long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses) {

    long long best = 0;
    std::size_t limit = std::size_t(1) << courses.size();

    for (std::size_t mask = 0; mask < limit; mask++) {

        if (!validSubset(courses, mask))
            continue;

        long long sum = 0;

        for (std::size_t i = 0; i < courses.size(); i++) {
            if (mask & (std::size_t(1) << i))
                sum += courses[i].enrollments;
        }

        if (sum > best)
            best = sum;
    }

    return best;
}

// Explore all valid classroom partitions.
static void searchRooms(
    const std::vector<Course>& courses,
    std::size_t index,
    std::vector<std::vector<Course>>& rooms,
    std::size_t& best) {

    if (index == courses.size()) {
        if (rooms.size() < best)
            best = rooms.size();

        return;
    }

    const Course& current = courses[index];

    // Try every existing classroom.
    for (std::size_t r = 0; r < rooms.size(); r++) {

        bool valid = true;

        for (const Course& other : rooms[r]) {
            if (overlaps(current, other)) {
                valid = false;
                break;
            }
        }

        if (valid) {
            rooms[r].push_back(current);

            searchRooms(courses, index + 1,
                rooms, best);

            rooms[r].pop_back();
        }
    }

    // Try opening a new classroom.
    rooms.push_back({ current });

    searchRooms(courses, index + 1, rooms, best);

    rooms.pop_back();
}

// Exhaustive ROOMS.
std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses) {

    std::size_t best = courses.size();

    std::vector<std::vector<Course>> rooms;

    searchRooms(courses, 0, rooms, best);

    return best;
}
