#pragma once

#include <sstream>
#include <string>

class TokenReader {
public:
	explicit TokenReader(const std::string& text);

	void Expect(const std::string& word);
	int ReadInt(int min_value, int max_value, const std::string& what);
	bool ReadFlag(const std::string& what);
	bool IsFinished();

private:
	std::istringstream stream_;
};
