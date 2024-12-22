#pragma once
#include <file-input/inputs-reader.h>

#ifdef TESTING

/**
 * Contains internal functions needed in file-input/inputs-reader.cpp. Only
 * exposed for testing.
 */
namespace fio::internal {
/**
 * @brief Read, parse, and return a file question_file as json.
 *
 * @details Read file from directory as specified in globals::QUESTIONS_PATH.
 *
 * @param question_id file name of the question to be read.
 * @return nlohmann::json parsed question file as a json.
 */
nlohmann::json read_questions_file(const std::string& question_id);

/**
 * @brief Parse inputs/outups field in json that may be in different formats.
 *
 * @details Below are the different supported json formats:
 * 1. String literals:
 * 	"A string with or without spaces"
 *
 * 2. Numbers (integers or floats):
 * 	3.14
 *
 * 3. Mixed Arrays of strings/numbers:
 *	["A string literal", 3.14, 2.71, 0]
 *
 * @param raw raw json format of the inputs/outputs data.
 * @return zeus::expected<std::string, std::string> parsed raw as a string if
 * successful, else error information in zeus::expected.
 */
zeus::expected<std::string, std::string> parse_io(const nlohmann::json& raw);

/**
 * @brief Parse an individual test case json and convert into test_case object.
 *
 * @param entry the test case in json format
 * @return fio::test_case a singular parsed readable object containing test case
 * information
 */
fio::test_case parse_test_case(const nlohmann::json& entry);

/**
 * @brief Parse questions json data into a vector of test_case objects.
 *
 * @note If a parsing error is encountered, return an empty vector.
 * @param data the json to parse from
 * @return std::vector<fio::test_case> vector of test_case structs. Empty if
 * data is malformed.
 */
std::vector<fio::test_case> parse_test_cases(const nlohmann::json& data);
}  // namespace fio::internal

#endif