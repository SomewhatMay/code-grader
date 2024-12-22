#pragma once

#include <string>
#include <vector>

namespace fio {
/**
 * @brief Return a vector of all available question_ids as strings.
 *
 * @details Returns, as a vector of strings, the list of all files under
 * globals::QUESTIONS_PATH.
 *
 * @return std::vector<std::string> the list of question_ids.
 */
std::vector<std::string> get_question_list();
}  // namespace fio