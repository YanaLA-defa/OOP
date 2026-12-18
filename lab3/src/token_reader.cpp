#include "token_reader.h"

#include "save_load_error.h"

TokenReader::TokenReader(const std::string& text) : stream_(text) {}

void TokenReader::Expect(const std::string& word) {
	std::string actual;
	if (!(stream_ >> actual) || actual != word) {
		throw SaveLoadError(SaveFailure::kInvalidData, "ожидалось «" + word + "»");
	}
}

int TokenReader::ReadInt(int min_value, int max_value, const std::string& what) {
	long long value = 0;
	if (!(stream_ >> value) || value < min_value || value > max_value) {
		throw SaveLoadError(SaveFailure::kInvalidData, "неверное значение: " + what);
	}
	return static_cast<int>(value);
}

bool TokenReader::ReadFlag(const std::string& what) {
	return ReadInt(0, 1, what) == 1;
}

bool TokenReader::IsFinished() {
	std::string extra;
	return !(stream_ >> extra);
}
