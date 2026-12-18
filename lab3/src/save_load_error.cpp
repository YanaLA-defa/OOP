#include "save_load_error.h"

SaveLoadError::SaveLoadError(SaveFailure failure, const std::string& message)
	: std::runtime_error(message), failure_(failure) {}

SaveFailure SaveLoadError::GetFailure() const {
	return failure_;
}
