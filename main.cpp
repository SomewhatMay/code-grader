#include <iostream>
#include <string>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;
namespace fs = std::filesystem;

void print_title(const string &title);
void get_questions(vector<string> *questions);
void get_question_name(string *question_name, vector<string> *questions);
void read_file_data(const string &file_path, vector<string> *data);
void get_inputs_outputs(const string &question_folder_path, vector<string> *inputs, vector<string> *outputs);

const string QUESTIONS_PATH = "./questions/";
const string PROGRAM_NAME = "program.cpp";

int main() {
	// Get Question Name
	vector<string> questions;
	get_questions(&questions);

	string question_name;
	get_question_name(&question_name, &questions);
	const string QUESTION_FOLDER_PATH = QUESTIONS_PATH + question_name;

	// inputs and outputs
	vector<string> inputs, outputs;
	get_inputs_outputs(QUESTION_FOLDER_PATH, &inputs, &outputs);

	return 0;
}

void print_title(const string &title) {
	cout << "--------------------\n" << title << '\n';
}

void get_questions(vector<string> *question_files) {
	print_title("QUESTIONS");
	for (const auto &entry : fs::directory_iterator(QUESTIONS_PATH)) {
		if (entry.is_directory()) {
			string file_name = entry.path().filename().string();
			cout << file_name << "\t";
			question_files->push_back(file_name);
		}
	}
	cout << '\n';
}

void get_question_name(string* question_name, vector<string> *questions) {
	bool valid = false;
	while (!valid) {
		cout << "Choose a question: ";
		getline(cin, *question_name);

		auto location = find(questions->begin(), questions->end(), *question_name);

		if (location != questions->end()) {
			valid = true;
		} else {
			cout << "Invalid file name. Try again.\n";
		}
	}
}

void read_file_data(const string& file_path, vector<string> *data) {
	ifstream file(file_path);
	if (!file) {
		cerr << "Unable to open file with path " << file_path << '\n';
		return;
	}

	string line, current_content;
	bool inside_brackets = false;

	while (getline(file, line)) {
		for (char c : line) {
			if (c == '[') {
				if (inside_brackets)
					throw runtime_error("Malformed input: Nested '[' found in file " + file_path);
				
				inside_brackets = true;
				current_content.clear();
			} else if (c == ']') { 
				if (!inside_brackets)
					throw runtime_error("Malformed input: Unexpected ']' found in file " + file_path);

				inside_brackets = false;
				data->push_back(current_content);
			} else if (inside_brackets) {
				current_content += c;
			}
		}

		if (inside_brackets) {
			current_content += '\n';
		}
	}

	if (inside_brackets) {
		throw runtime_error("Malformed input: Unclosed '[' in file " + file_path);
	}
}

void get_inputs_outputs(const string &question_folder_path, vector<string> *inputs, vector<string> *outputs) {
	// FIXME check if the files exist
	read_file_data(question_folder_path + "/inputs.txt", inputs);
	read_file_data(question_folder_path + "/outputs.txt", outputs);
}