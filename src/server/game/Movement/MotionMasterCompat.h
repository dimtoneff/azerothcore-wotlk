/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef ACORE_MOTIONMASTER_COMPAT_H
#define ACORE_MOTIONMASTER_COMPAT_H

// Temporary develop-only shim restoring the include dropped from MotionMaster.h
// by #29669 (b25b8f053) so unmodified modules using Unit::movespline keep
// compiling. Delete this header and its hook in MotionMaster.h once modules
// include "Spline/MoveSpline.h" directly (remove after 2027-05-31).
#include "Spline/MoveSpline.h"

#endif // ACORE_MOTIONMASTER_COMPAT_H
