#include "result_describer.h"

std::string ResultDescriber::Describe(MoveResult result) const {
	switch (result) {
		case MoveResult::kMoved:
			return "перемещение выполнено";
		case MoveResult::kInteracted:
			return "взаимодействие выполнено";
		case MoveResult::kInvalidDirection:
			return "недопустимое направление";
		case MoveResult::kRobotDestroyed:
			return "робот уничтожен";
		case MoveResult::kSlowed:
			return "робот замедлен и не может двигаться";
		case MoveResult::kOutOfField:
			return "попытка выйти за границу поля";
		case MoveResult::kImpassable:
			return "клетка непроходима";
		case MoveResult::kBlockedByFactory:
			return "клетка занята заводом";
		case MoveResult::kNotEnoughMovePoints:
			return "не хватает очков движения";
	}
	return "неизвестный результат";
}

std::string ResultDescriber::Describe(AbilityUseResult result) const {
	switch (result) {
		case AbilityUseResult::kUsed:
			return "способность применена";
		case AbilityUseResult::kNoSuchAbility:
			return "такой способности нет";
		case AbilityUseResult::kWrongAbilityKind:
			return "способность нельзя применить таким образом";
		case AbilityUseResult::kOverloaded:
			return "перегрузка: способность не сработала";
		case AbilityUseResult::kNotEnoughEnergy:
			return "не хватает энергии";
		case AbilityUseResult::kInvalidTarget:
			return "недопустимая цель способности";
		case AbilityUseResult::kLimitReached:
			return "лимит применений способностей в этом ходу исчерпан";
	}
	return "неизвестный результат";
}
