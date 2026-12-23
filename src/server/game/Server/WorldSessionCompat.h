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

#ifndef WorldSessionCompat_h__
#define WorldSessionCompat_h__

// Temporary develop-only shim for the legacy one-argument vendor call from modules.
// Delete this header and the AC_WORLDSESSION_COMPAT_MEMBERS hook in WorldSession.h together.

// The legacy API only knew the vendor list entry, not the vendor it belonged to, so the
// GUID stays empty. Player::BuyItemFromVendorSlot() applies the entry only when the
// session's vendor GUID matches the vendor it is called with, so an empty GUID falls back
// to the creature's own list: the list the legacy call was made for.
// WorldSession::HandleItemRefund() also checks the GUID, so a refund attempted after a
// legacy SetCurrentVendor() is refused. Neither gap affects a caller that only resets the
// session before buying from the creature's own list.
#define AC_WORLDSESSION_COMPAT_MEMBERS \
    [[deprecated("temporary vendor compat shim - use SetCurrentVendor(vendorGuid, vendorEntry); " \
                 "remove after 2027-06-30")]] \
    void SetCurrentVendor(uint32 vendorEntry) \
    { \
        _currentVendorGuid = ObjectGuid::Empty; \
        m_currentVendorEntry = vendorEntry; \
    }

#endif // WorldSessionCompat_h__
