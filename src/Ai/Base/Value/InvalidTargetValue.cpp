/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "InvalidTargetValue.h"
#include "AttackersValue.h"
#include "Playerbots.h"
#include "PvpValues.h"
#include "Unit.h"
#include <algorithm>

bool InvalidTargetValue::Calculate()
{
    Unit* target = AI_VALUE(Unit*, qualifier);
    if (IsUnavailableCombatTarget(bot, target))
        return true;

    Unit* enemy = AI_VALUE(Unit*, "enemy player target");
    if (target && enemy && target == enemy && target->IsAlive())
        return false;

    if (target && qualifier == "current target")
    {
        return target->GetMapId() != bot->GetMapId() || target->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
               target->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) || target->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE_2) ||
               !target->IsVisible() || !target->IsAlive() || target->IsPolymorphed() ||
               (target->IsCharmed() && target->IsPlayer() &&  // only a mind-controlled teammate is off limits
                target->ToPlayer()->GetTeamId(true) == bot->GetTeamId(true)) ||
               target->HasFearAura() || target->HasUnitState(UNIT_STATE_ISOLATED) || target->IsFriendlyTo(bot) ||
               !AttackersValue::IsPossibleTarget(target, bot) ||
               (!bot->IsWithinLOSInMap(target) && !IsOrderedTankTarget(target));
    }

    return !target;
}

// A tank keeps its ordered target out of sight. Without this it walks back and forth where terrain hides the target.
bool InvalidTargetValue::IsOrderedTankTarget(Unit* target)
{
    if (!PlayerbotAI::IsTank(bot) || botAI->HasStrategy("stay", botAI->GetState()) ||
        !bot->IsWithinDistInMap(target, sPlayerbotAIConfig.SightDistance))
        return false;

    GuidVector const ordered = AI_VALUE(GuidVector, "prioritized targets");
    return std::find(ordered.begin(), ordered.end(), target->GetGUID()) != ordered.end();
}
