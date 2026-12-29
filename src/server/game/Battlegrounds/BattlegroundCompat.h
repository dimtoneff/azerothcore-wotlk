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

#ifndef ACORE_BATTLEGROUND_COMPAT_H
#define ACORE_BATTLEGROUND_COMPAT_H

// Temporary develop-only shim restoring Player.h's pre-#29525 transitive include of
// Battleground.h (ArenaType, SPELL_WAITING_FOR_RESURRECT, BattlegroundDesertionType)
// for unmodified upstream modules. Cycle-free: Battleground.h's transitive closure
// does not include Player.h.
// Delete this header and its hook in Player.h once modules include Battleground.h
// directly (remove after 2026-12-31).
#include "Battleground.h"

#endif // ACORE_BATTLEGROUND_COMPAT_H
