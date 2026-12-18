#pragma once

#include <stdexcept>
#include <string>

#include "save_failure.h"

class SaveLoadError : public std::runtime_error {
public:
	SaveLoadError(SaveFailure failure, const std::string& message);

	SaveFailure GetFailure() const;

private:
	SaveFailure failure_;
};
