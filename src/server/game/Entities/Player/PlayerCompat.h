/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef ACORE_PLAYER_COMPAT_H
#define ACORE_PLAYER_COMPAT_H

// Temporary develop-only shim restoring the six includes removed from Player.h by
// #29525 (ebc472e27) so unmodified upstream modules keep compiling with ArenaType,
// SPELL_WAITING_FOR_RESURRECT, BattlegroundDesertionType, sCharacterCache,
// GameTime::, SpellInfo and WorldSession. Safe by construction: Player.h had all
// six transitively before #29525.
// Delete this header and its hook in Player.h once modules include those headers
// directly (remove after 2027-05-31).
#include "Battleground.h"
#include "CharacterCache.h"
#include "DBCStores.h"
#include "GameTime.h"
#include "SpellInfo.h"
#include "WorldSession.h"

#endif // ACORE_PLAYER_COMPAT_H
