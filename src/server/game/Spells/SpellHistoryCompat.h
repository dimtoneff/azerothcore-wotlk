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

#ifndef SpellHistoryCompat_h__
#define SpellHistoryCompat_h__

// Temporary develop-only shim for legacy cooldown calls from modules.
// Delete this header and the AC_SPELLHISTORY_COMPAT_MEMBERS hook in Unit.h together.
#include "SpellHistory.h"
#include <chrono>
#include <unordered_map>

namespace SpellHistoryCompat
{
    struct SpellCooldown
    {
        uint32 end{0};
        uint16 category{0};
        uint32 itemid{0};
        uint32 maxduration{0};
        bool sendToSpectator{false};
        bool needSendToClient{true};
    };

    using SpellCooldowns = std::unordered_map<uint32, SpellCooldown>;

    class GlobalCooldownMgrProxy
    {
    public:
        explicit GlobalCooldownMgrProxy(SpellHistory* history) : _history(history) { }

        [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                     "HasGlobalCooldown(); remove after 2026-12-31")]]
        bool HasGlobalCooldown(SpellInfo const* spellInfo) const
        {
            return _history->HasGlobalCooldown(spellInfo);
        }

        [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                     "GetRemainingGlobalCooldown(); remove after 2026-12-31")]]
        uint32 GetGlobalCooldown(SpellInfo const* spellInfo) const
        {
            return _history->GetRemainingGlobalCooldown(spellInfo);
        }

        [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                     "AddGlobalCooldown(); remove after 2026-12-31")]]
        void AddGlobalCooldown(SpellInfo const* spellInfo, uint32 duration)
        {
            _history->AddGlobalCooldown(spellInfo, duration);
        }

        [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                     "CancelGlobalCooldown(); remove after 2026-12-31")]]
        void CancelGlobalCooldown(SpellInfo const* spellInfo) { _history->CancelGlobalCooldown(spellInfo); }

    private:
        SpellHistory* _history;
    };

    // Alias so legacy declarations naming GlobalCooldownMgr still compile.
    using GlobalCooldownMgr = GlobalCooldownMgrProxy;

    // Spell-map only: GetRemainingCooldown() also counts category cooldowns, which changes legacy meaning.
    inline uint32 GetRemainingSpellCooldown(SpellHistory const* history, uint32 spellId)
    {
        SpellHistory::CooldownStorageType const& cooldowns = history->GetSpellCooldowns();
        // Cooldowns are keyed by spell and item entry; legacy callers only know the spell.
        // Use the spell's first entry: the spell itself, else its first item entry.
        auto itr = cooldowns.lower_bound(SpellHistory::SpellCooldownKey{spellId, 0});
        if (itr == cooldowns.end() || itr->first.SpellId != spellId)
            return 0;

        auto now = GameTime::GetSystemTime();
        if (itr->second.CooldownEnd <= now)
            return 0;

        auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(itr->second.CooldownEnd - now);
        return static_cast<uint32>(remaining.count());
    }

    // Read-only legacy snapshot; callers only inspect it, no new cooldown state is created.
    inline SpellCooldowns BuildSpellCooldownSnapshot(SpellHistory const* history)
    {
        SpellCooldowns snapshot;
        uint32 now = static_cast<uint32>(GameTime::GetGameTimeMS().count());
        // Keyed by spell only: a spell held by several items collapses to its first entry.
        for (auto const& [key, entry] : history->GetSpellCooldowns())
        {
            SpellCooldown cooldown;
            cooldown.end = now + GetRemainingSpellCooldown(history, key.SpellId);
            cooldown.category = static_cast<uint16>(entry.CategoryId);
            cooldown.itemid = entry.ItemId;
            cooldown.maxduration = 0;
            cooldown.needSendToClient = true;
            cooldown.sendToSpectator = entry.SpectatorDuration != 0;
            snapshot.emplace(key.SpellId, cooldown);
        }
        return snapshot;
    }
}

// Expands to inline Unit members. Keep this hook out of Unit's cooldown method block.
#define AC_SPELLHISTORY_COMPAT_MEMBERS \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "HasCooldown(spellId, 0, true); remove after 2026-12-31")]] \
    virtual bool HasSpellCooldown(uint32 spellId) const { return GetSpellHistory()->HasCooldown(spellId, 0, true); } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "AddCooldown(); remove after 2026-12-31")]] \
    /* needSendToClient is not emulated (no caller passes it); new SpellHistory sends \
       entries to clients on relog where the old flag=false did not. */ \
    virtual void AddSpellCooldown(uint32 spellId, uint32 itemId, uint32 durationMs, \
                          bool /*needSendToClient*/ = false, bool forceSendToSpectator = false) \
    { \
        GetSpellHistory()->AddCooldown(spellId, itemId, std::chrono::milliseconds(durationMs)); \
        if (forceSendToSpectator) \
            GetSpellHistory()->AnnounceToSpectators(SpellHistory::SpellCooldownKey{spellId, 0}, durationMs); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "ResetCooldown(); remove after 2026-12-31")]] \
    void RemoveSpellCooldown(uint32 spellId, bool update = false) \
    { \
        GetSpellHistory()->ResetCooldown(spellId, update); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "ResetAllCooldowns(); remove after 2026-12-31")]] \
    void RemoveAllSpellCooldown() { GetSpellHistory()->ResetAllCooldowns(); } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "GetSpellCooldowns(); remove after 2026-12-31")]] \
    uint32 GetSpellCooldownDelay(uint32 spellId) const \
    { \
        return SpellHistoryCompat::GetRemainingSpellCooldown(GetSpellHistory(), spellId); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "GetSpellCooldowns(); remove after 2026-12-31")]] \
    uint32 GetSpellCooldown(uint32 spellId) const \
    { \
        return SpellHistoryCompat::GetRemainingSpellCooldown(GetSpellHistory(), spellId); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "GetSpellCooldowns(); remove after 2026-12-31")]] \
    /* Read-only detached snapshot: only .category is faithful. .end is rebuilt from \
       game-ms + remaining; do not use it for new timing decisions. maxduration is \
       unavailable (0) and needSendToClient is not preserved. */ \
    SpellHistoryCompat::SpellCooldowns GetSpellCooldownMap() const \
    { \
        return SpellHistoryCompat::BuildSpellCooldownSnapshot(GetSpellHistory()); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "GetSpellCooldowns(); remove after 2026-12-31")]] \
    SpellHistoryCompat::SpellCooldowns GetSpellCooldownMap() \
    { \
        return static_cast<Unit const*>(this)->GetSpellCooldownMap(); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "GetSpellCooldowns(); remove after 2026-12-31")]] \
    SpellHistoryCompat::SpellCooldowns GetSpellCooldowns() const \
    { \
        return SpellHistoryCompat::BuildSpellCooldownSnapshot(GetSpellHistory()); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "GetSpellCooldowns(); remove after 2026-12-31")]] \
    SpellHistoryCompat::SpellCooldowns GetSpellCooldowns() \
    { \
        return static_cast<Unit const*>(this)->GetSpellCooldowns(); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "HasItemCooldown(); remove after 2026-12-31")]] \
    virtual bool HasSpellItemCooldown(uint32 spellId, uint32 itemId) const \
    { \
        return GetSpellHistory()->HasItemCooldown(spellId, itemId); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "ModifyCooldown(); remove after 2026-12-31")]] \
    void ModifySpellCooldown(uint32 spellId, int32 cooldownModMs) \
    { \
        GetSpellHistory()->ModifyCooldown(spellId, cooldownModMs); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "ResetCooldowns(); remove after 2026-12-31")]] \
    void RemoveCategoryCooldown(uint32 cat) \
    { \
        GetSpellHistory()->ResetCooldowns([cat](SpellHistory::CooldownStorageType::iterator const& itr) \
        { \
            return itr->second.CategoryId == cat; \
        }, true); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "StartCooldown(); remove after 2026-12-31")]] \
    void AddSpellAndCategoryCooldowns(SpellInfo const* info, uint32 itemId, \
                                      Spell* spell = nullptr, bool infinityCooldown = false) \
    { \
        GetSpellHistory()->StartCooldown(info, itemId, spell, infinityCooldown); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "SendCooldownEvent(); remove after 2026-12-31")]] \
    void SendCooldownEvent(SpellInfo const* info, uint32 itemId = 0, \
                           Spell* spell = nullptr, bool setCooldown = true) \
    { \
        GetSpellHistory()->SendCooldownEvent(info, itemId, spell, setCooldown); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "LockSpellSchool(); remove after 2026-12-31")]] \
    virtual void ProhibitSpellSchool(SpellSchoolMask mask, uint32 ms) \
    { \
        GetSpellHistory()->LockSpellSchool(mask, ms); \
    } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "IsSchoolLocked(); remove after 2026-12-31")]] \
    bool IsSpellProhibited(SpellSchoolMask mask) const { return GetSpellHistory()->IsSchoolLocked(mask); } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()->" \
                 "ResetSchoolLockouts(); remove after 2026-12-31")]] \
    void ClearProhibitedSpellTimers() { GetSpellHistory()->ResetSchoolLockouts(); } \
    [[deprecated("temporary SpellHistory compat shim — use GetSpellHistory()" \
                 " for global cooldowns; remove after 2026-12-31")]] \
    SpellHistoryCompat::GlobalCooldownMgrProxy GetGlobalCooldownMgr() \
    { \
        return SpellHistoryCompat::GlobalCooldownMgrProxy(GetSpellHistory()); \
    } \
    static constexpr uint32 infinityCooldownDelay = 0x9A7EC800; \
    static constexpr uint32 infinityCooldownDelayCheck = 0x4D3F6400;

#endif // SpellHistoryCompat_h__
