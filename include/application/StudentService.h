#pragma once
#include "infrastructure/IStudentRepository.h"
#include "infrastructure/Validator.h"
#include "domain/Student.h"
#include "common/Result.h"
#include <optional>

namespace Application {

// Forward-declare AllocationService to break circular include
class AllocationService;

class StudentService {
private:
    Infrastructure::IStudentRepository* studentRepository;
    Infrastructure::Validator* validator;
    AllocationService* allocationService; // for cascading release on delete (Fix 2)

public:
    StudentService(Infrastructure::IStudentRepository* repo,
                   Infrastructure::Validator* val,
                   AllocationService* allocSvc = nullptr);

    // Fix 6: validation happens here — UI validation is a UX layer on top, not a guard.
    // Fix 7: returns Result so UI can show the exact reason for failure.
    Common::Result registerStudent(Domain::Student& s); // populates s.id
    Common::Result updateStudent(const Domain::Student& s);
    Common::Result removeStudent(int id); // Fix 2: releases room before delete

    std::optional<Domain::Student> findStudentById(int id);
    std::vector<Domain::Student> listAllStudents();
    int nextStudentId() const;
};

} // namespace Application
