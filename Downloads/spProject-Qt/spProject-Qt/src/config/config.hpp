#pragma once
#include <string>
#include <cstdint>

namespace Size
{
    inline constexpr int kMIN_SIZE_OF_TEAMS = 10;
    inline constexpr int kMIN_SIZE_OF_JUDGES = 5;
    inline constexpr int kMIN_SIZE_OF_EVALUATIONS = 30;
    inline constexpr int kMIN_SIZE_OF_ADMINS = 2;
}

namespace Precision
{
    inline constexpr int kFLOAT_PRECISION = 5;
    inline constexpr int kDOUBLE_PRECISION = 5;
}

#ifndef DATA_PATH
#define DATA_PATH "./dataFiles/"
#endif

namespace Paths
{
    const std::string kTEAMS_FILE      = std::string(DATA_PATH) + "teams.txt";
    const std::string kEVALUATION_FILE = std::string(DATA_PATH) + "evaluations.txt";
    const std::string kJUDGES_FILE     = std::string(DATA_PATH) + "judges.txt";
    const std::string kADMINS_FILE     = std::string(DATA_PATH) + "admins.txt";
}

namespace EntityType { enum EntityType { TEAM, JUDGE, EVALUATION, ADMIN }; }
namespace ProgramTypes { enum ProgramTypes { TEAM, JUDGE, EVALUATION, ADMIN, STRING, INT, FLOAT, DOUBLE, NONE }; }
namespace RoleType { enum RoleType { TEAM, JUDGE, ADMIN, ANONYMOUS }; }
namespace Status
{
    enum StatusType
    {
        STATUS_200_OK, STATUS_201_CREATED, STATUS_202_ACCEPTED,
        STATUS_204_NO_CONTENT, STATUS_401_UNAUTHORIZED, STATUS_404_NOT_FOUND,
    };
}

struct Team {
    std::string team_id_, team_name_, university_name_, project_title_;
    unsigned short number_of_members_;
    float final_score_;
    unsigned short rank_;
};
struct Judge {
    std::string judge_id_, name_, specialty_, username_, password_;
};
struct Evaluation {
    std::string evaluation_id_, team_id_, judge_id_;
    unsigned short innovation_score_, technical_score_, presentation_score_, total_score_;
};
struct Admin {
    std::string admin_id_, username_, password_;
};
struct CurrentUser { void *user_ptr_; RoleType::RoleType user_type_; };
struct Response { const void *content_ptr_; ProgramTypes::ProgramTypes content_type_; Status::StatusType status_; };
