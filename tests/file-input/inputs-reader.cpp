#define TESTING

#include <file-input/inputs-reader-internal.hpp>
// #include <file-input/inputs-reader.h>

#include <globals.h>

#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <zeus/expected.hpp>

#include "gtest/gtest.h"
#include "stdio.h"

using namespace nlohmann::literals;
using json = nlohmann::json;
// using namespace fio;

// get_test_cases();
/**
 * @note Ensure that you have resources/questions/magic-translator.json in your
 * project!
 */
namespace {
TEST(GetTestCases, NonexistentQuestionId) {
  std::vector<fio::test_case> result =
      fio::get_test_cases("invalid-question.json");

  EXPECT_TRUE(result.empty()) << result.size();
}

TEST(GetTestCases, ExistantFile) {
  std::vector<fio::test_case> result =
      fio::get_test_cases("magic-translator.json");

  ASSERT_TRUE(result.size() == 2)
      << "Ensure you have the unmodified version of the "
         "resources/questions/magic-translator.json file in your project.";

  EXPECT_EQ(result[0].title, "Natural Numbers");
  EXPECT_EQ(result[0].description, "Regular test for some numbers");
  EXPECT_EQ(result[0].inputs, "3\n3\n6\n1");
  EXPECT_EQ(result[0].outputs, "10\n18");

  EXPECT_EQ(result[1].title, "Non-positive Numbers");
  EXPECT_EQ(result[1].description, "Try something a bit more spicy");
  EXPECT_EQ(result[1].inputs, "4\n0\n-1\n-10\n-2");
  EXPECT_EQ(result[1].outputs, "-13\n0");
}
}  // namespace

// read_questions_file()
namespace {
TEST(ReadQuestionsFile, NonexistantFile) {
  std::string invalid_question_id = "invalid-question.json";

  json result = fio::internal::read_questions_file(invalid_question_id);

  // Test that the result is an empty array when the file can't be opened
  ASSERT_TRUE(result.is_array());
  ASSERT_TRUE(result.empty());
}

/**
 * @note Ensure that you have resources/questions/magic-translator.json in your
 * project!
 */
TEST(ReadQuestionsFile, FileExists) {
  json result = fio::internal::read_questions_file("magic-translator.json");

  ASSERT_TRUE(result.is_array());
  ASSERT_FALSE(result.empty())
      << "Ensure you have resources/questions/magic-translator.json in your "
         "project to continue testing!\n";

  EXPECT_EQ(result, json::parse(R"([
    {
        "title": "Natural Numbers",
        "description": "Regular test for some numbers",
        "inputs": "3\n3\n6\n1",
        "outputs": "10\n18"
    },
    {
        "title": "Non-positive Numbers",
        "description": "Try something a bit more spicy",
        "inputs": ["4", "0", "-1", "-10", "-2"],
        "outputs": ["-13", "0"]
    }
])")) << "Ensure that you have the original and unmodified version of "
         "resources/questions/magic-translator.json in your project.";
}
}  // namespace

// parse_io()
namespace {
TEST(ParseIO, EmptyString) {
  zeus::expected<std::string, std::string> result =
      fio::internal::parse_io(json::parse(R"(
      "")"));

  EXPECT_TRUE(result.has_value());
  EXPECT_EQ(*result, "");
}

TEST(ParseIO, SpacedString) {
  zeus::expected<std::string, std::string> result =
      fio::internal::parse_io(json::parse(R"("a b $ d")"));

  EXPECT_TRUE(result.has_value());
  EXPECT_EQ(*result, "a b $ d");
}

TEST(ParseIO, SpacedNumerics) {
  zeus::expected<std::string, std::string> result =
      fio::internal::parse_io(json::parse(R"("1 2 3.14 4")"));

  EXPECT_TRUE(result.has_value());
  EXPECT_EQ(*result, "1 2 3.14 4");
}

TEST(ParseIO, NewLinedString) {
  zeus::expected<std::string, std::string> result =
      fio::internal::parse_io(json::parse(R"("a\nb\n$\nd")"));

  EXPECT_TRUE(result.has_value());
  EXPECT_EQ(*result, "a\nb\n$\nd");
}

TEST(ParseIO, NewLinedNumerics) {
  zeus::expected<std::string, std::string> result =
      fio::internal::parse_io(json::parse(R"("1\n2\n3.14\n4")"));

  EXPECT_TRUE(result.has_value());
  EXPECT_EQ(*result, "1\n2\n3.14\n4");
}

TEST(ParseIO, ArrayedString) {
  zeus::expected<std::string, std::string> result =
      fio::internal::parse_io(json::parse(R"(
    [
      "1",
      "2.1",
      "c",
      "$"
    ]
  )"));

  EXPECT_TRUE(result.has_value());
  EXPECT_EQ(*result, "1\n2.1\nc\n$");
}

TEST(ParseIO, ArrayedNumerics) {
  zeus::expected<std::string, std::string> result =
      fio::internal::parse_io(json::parse(R"([
      1,
      2.1,
      3,
      4
    ])"));

  EXPECT_TRUE(result.has_value());
  EXPECT_EQ(*result, "1\n2.1\n3\n4");
}
}  // namespace

// parse_test_case()
namespace {
TEST(ParseTestCase, EmptyJson) {
  EXPECT_THROW(
      {
        fio::internal::parse_test_case(json::parse(R"({
    })"));
      },
      json::out_of_range);
}

TEST(ParseTestCase, EmptyData) {
  fio::test_case data = fio::internal::parse_test_case(json::parse(R"({
    "title": "",
    "description": "",
    "inputs": "",
    "outputs": ""
  })"));

  EXPECT_EQ(data.title, "");
  EXPECT_EQ(data.description, "");
  EXPECT_EQ(data.inputs, "");
  EXPECT_EQ(data.outputs, "");
}

TEST(ParseTestCase, RegularData) {
  fio::test_case data = fio::internal::parse_test_case(json::parse(R"({
    "title": "This is a title!",
    "description": "This is a description!",
    "inputs": "1\n3.14\n2.71",
    "outputs": [10, 12.0, "Hello, there!"]
  })"));

  EXPECT_EQ(data.title, "This is a title!");
  EXPECT_EQ(data.description, "This is a description!");
  EXPECT_EQ(data.inputs, "1\n3.14\n2.71");
  EXPECT_EQ(data.outputs, "10\n12.0\nHello, there!");
}
}  // namespace

// parse_test_cases()
namespace {
TEST(ParseTestCases, SingleLineIO) {
  std::vector<fio::test_case> result =
      fio::internal::parse_test_cases(json::parse(R"(
        [
            {
                "title": "This is a title",
                "description": "This is a description",
                "inputs": "3\n3\n6\n1",
                "outputs": "10\n18"
            }
        ]
    )"));

  ASSERT_TRUE(result.size() > 0);

  EXPECT_EQ(result[0].title, "This is a title");
  EXPECT_EQ(result[0].description, "This is a description");

  EXPECT_EQ(result[0].inputs, "3\n3\n6\n1");
  EXPECT_EQ(result[0].outputs, "10\n18");
}

TEST(ParseTestCases, MultiLineStringIO) {
  std::vector<fio::test_case> result =
      fio::internal::parse_test_cases(json::parse(R"(
        [
            {
                "title": "This is a title",
                "description": "This is a description",
                "inputs": [
                  "3",
                  "3",
                  "6",
                  "1"
                ],
                "outputs": [
                  "10",
                  "18"
                ]
            }
        ]
    )"));

  EXPECT_EQ(result[0].inputs, "3\n3\n6\n1");
  EXPECT_EQ(result[0].outputs, "10\n18");
}

TEST(ParseTestCases, MultiLineNumberIO) {
  std::vector<fio::test_case> result =
      fio::internal::parse_test_cases(json::parse(R"(
        [
            {
                "title": "This is a title",
                "description": "This is a description",
                "inputs": [
                  3,
                  3,
                  6,
                  1
                ],
                "outputs": [
                  10,
                  18
                ]
            }
        ]
    )"));

  EXPECT_EQ(result[0].inputs, "3\n3\n6\n1");
  EXPECT_EQ(result[0].outputs, "10\n18");
}

TEST(ParseTestCases, MultiLineNumberFloatIO) {
  std::vector<fio::test_case> result =
      fio::internal::parse_test_cases(json::parse(R"(
        [
            {
                "title": "This is a title",
                "description": "This is a description",
                "inputs": [
                  3.0,
                  3.1,
                  6.2,
                  1.3
                ],
                "outputs": [
                  10.4,
                  18.5
                ],

                "outputType": "float",
                "round": 2
            }
        ]
    )"));

  EXPECT_EQ(result[0].inputs, "3.0\n3.1\n6.2\n1.3");
  EXPECT_EQ(result[0].outputs, "10.4\n18.5");
}

TEST(ParseTestCases, MultiLineNumberFloatRoundIO) {
  std::vector<fio::test_case> result =
      fio::internal::parse_test_cases(json::parse(R"(
        [
            {
                "title": "This is a title",
                "description": "This is a description",
                "inputs": [
                  3.0,
                  3.1,
                  6.2,
                  1.3
                ],
                "outputs": [
                  10.4,
                  18.5
                ],

                "outputType": "float",
                "round": 1
            }
        ]
    )"));

  EXPECT_EQ(result[0].inputs, "3.0\n3.1\n6.2\n1.3");
  EXPECT_EQ(result[0].outputs, "10.4\n18.5");
}

TEST(ParseTestCases, MultiLineOtherIO) {
  std::vector<fio::test_case> result =
      fio::internal::parse_test_cases(json::parse(R"(
        [
            {
                "title": "This is a title",
                "description": "This is a description",
                "inputs": [
                  [
                    3,
                    3,
                    6,
                    1
                  ]
                ],
                "outputs": [
                  [
                    10,
                    18
                  ]
                ]
            }
        ]
    )"));

  // It does not parse anything other than numbers and strings
  EXPECT_EQ(result[0].inputs, "");
  EXPECT_EQ(result[0].outputs, "");
}
}  // namespace
