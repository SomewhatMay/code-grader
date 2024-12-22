#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <zeus/expected.hpp>

/**
 * @brief FileIO namespace for dealing with everything files related.
 */
namespace fio {
/**
 * @brief The structure of each test case in each question file in a c++
 * usable format.
 */
struct test_case {
  std::string title;
  std::string description;
  std::string inputs;
  std::string outputs;

  test_case() : title(""), description(""), inputs(""), outputs("") {}

  /**
   * @return std::string a readable format of this object.
   */
  std::string to_string() {
    return "object<test_case>\nTitle: " + title + "\nDesc: " + description +
           "\nInputs: " + inputs + "\nOutputs" + outputs + "\n";
  }
};

/**
 * @brief Parse, read and return a vector of test cases as test_case objects in
 * question question_id.
 *
 * @note if any test cases are malformed, return default (uninitialized)
 * test_case objects instead, and output the corresponding error information in
 * the std::cerr.
 *
 * @param question_id the question to parse and read from.
 * @return std::vector<test_case> the test cases as defined in the given
 * question.
 */
std::vector<test_case> get_test_cases(const std::string& question_id);
}  // namespace fio