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

#ifndef ACORE_WORLDCONFIG_COMPAT_H
#define ACORE_WORLDCONFIG_COMPAT_H

// Temporary develop-only shim for upstream modules that relied on sConfigMgr,
// CONFIG_*, sSpellStore, GOState and the database pools (WorldDatabase,
// CharacterDatabase, LoginDatabase) being pulled in transitively by public game
// headers before #29509, #29525 and #29670 decoupled them.
// Delete this header and its hooks in Object.h and IWorld.h once modules
// include those headers directly (remove after 2027-05-31).
#include "Config.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "GameObjectData.h"
#include "WorldConfig.h"

#endif // ACORE_WORLDCONFIG_COMPAT_H
