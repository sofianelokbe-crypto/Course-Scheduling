
#include <iostream>
#include "Algorithms.h"

// Print a single course.
static void printCourse(const Course& course) {
    std::cout << course.id << " "
        << course.start << " "
        << course.finish << " "
        << course.enrollments << "\n";
}

// Calculate total enrollments.
static long long totalEnrollments(
    const std::vector<Course>& courses) {

    long long total = 0;

    for (const Course& course : courses)
        total += course.enrollments;

    return total;
}

int main() {

    int n;
    std::cin >> n;

    std::vector<Course> courses(n);

    // Read input.
    for (int i = 0; i < n; i++) {
        std::cin >> courses[i].id
            >> courses[i].start
            >> courses[i].finish
            >> courses[i].enrollments;
    }

    // Sort a copy by finish time.
    std::vector<Course> sorted = courses;
    mergeSort(sorted);

    // Run the three algorithms.
    auto countResult = selectCourses(sorted);
    auto roomsResult = allocateClassrooms(courses);
    auto dpResult = selectCoursesDP(sorted);

    // Print COUNT.
    std::cout << "COUNT\n";
    std::cout << countResult.size() << " "
        << totalEnrollments(countResult) << "\n";

    for (const Course& course : countResult)
        printCourse(course);

    // Print ROOMS.
    std::cout << "ROOMS\n";
    std::cout << roomsResult.size() << "\n";

    for (std::size_t i = 0; i < roomsResult.size(); i++) {
        for (const Course& course : roomsResult[i]) {
            std::cout << i + 1 << " ";
            printCourse(course);
        }
    }

    // Print ENROLLMENTS.
    std::cout << "ENROLLMENTS\n";
    std::cout << dpResult.size() << " "
        << totalEnrollments(dpResult) << "\n";

    for (const Course& course : dpResult)
        printCourse(course);

    return 0;
}
