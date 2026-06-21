#include "application/StudentService.h"
#include "application/AllocationService.h"

namespace Application {

StudentService::StudentService(Infrastructure::IStudentRepository* repo,
                               Infrastructure::Validator* val,
                               AllocationService* allocSvc)
    : studentRepository(repo), validator(val), allocationService(allocSvc) {}

Common::Result StudentService::registerStudent(Domain::Student& s) {
    if (!validator->isNotEmpty(s.getFullName())) return Common::Result::fail("Name cannot be empty");
    if (!validator->isNotEmpty(s.getDepartment())) return Common::Result::fail("Department cannot be empty");
    if (!validator->isValidStudentNumber(s.getStudentNumber())) return Common::Result::fail("Invalid student number");
    if (!validator->isValidEmail(s.getEmail())) return Common::Result::fail("Invalid email address");

    studentRepository->save(s);
    return Common::Result::success();
}

Common::Result StudentService::updateStudent(const Domain::Student& s) {
    if (!validator->isNotEmpty(s.getFullName())) return Common::Result::fail("Name cannot be empty");
    if (!validator->isValidEmail(s.getEmail())) return Common::Result::fail("Invalid email address");

    if (studentRepository->update(s)) {
        return Common::Result::success();
    }
    return Common::Result::fail("Student not found");
}

Common::Result StudentService::removeStudent(int id) {
    // Fix 2: Cascade delete — release student from their room before deleting
    if (allocationService) {
        allocationService->releaseStudentFromRoom(id);
    }
    if (studentRepository->remove(id)) {
        return Common::Result::success();
    }
    return Common::Result::fail("Failed to remove student from repository");
}

std::optional<Domain::Student> StudentService::findStudentById(int id) {
    return studentRepository->findById(id);
}

std::vector<Domain::Student> StudentService::listAllStudents() {
    return studentRepository->findAll();
}

int StudentService::nextStudentId() const {
    return studentRepository->nextId();
}

} // namespace Application
