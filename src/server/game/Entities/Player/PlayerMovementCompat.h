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

#ifndef ACORE_PLAYER_MOVEMENT_COMPAT_H
#define ACORE_PLAYER_MOVEMENT_COMPAT_H

// Temporary develop-only shim restoring the Player movement API moved into
// PlayerMovementMgr by #29651 (2c2017d42) so unmodified modules keep compiling.
// Declarations only: Player.h must not include PlayerMovementMgr.h, preserving
// the header-decoupling win of #29651. Forwarding definitions live in Player.cpp.
// Delete this header, the AC_PLAYER_MOVEMENT_COMPAT_MEMBERS hook in Player.h and
// the forwarding block in Player.cpp once modules call GetMovementMgr() directly
// (remove after 2027-06-30).

struct MovementInfo;
class Player;

#define AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED(method) \
    [[deprecated("temporary PlayerMovementMgr compat shim - use GetMovementMgr()." method \
                 "(); remove after 2027-06-30")]]

namespace PlayerMovementCompat
{
    enum class RecallField : uint8
    {
        Map,
        X,
        Y,
        Z,
        O
    };

    template <RecallField Field>
    struct RecallProxy;

    template <>
    struct RecallProxy<RecallField::Map>
    {
        explicit RecallProxy(Player& owner) : _owner(owner) { }

        AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetRecallPosition().GetMapId()")
        operator uint32() const;

    private:
        Player& _owner;
    };

    template <>
    struct RecallProxy<RecallField::X>
    {
        explicit RecallProxy(Player& owner) : _owner(owner) { }

        AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetRecallPosition().GetPositionX()")
        operator float() const;

    private:
        Player& _owner;
    };

    template <>
    struct RecallProxy<RecallField::Y>
    {
        explicit RecallProxy(Player& owner) : _owner(owner) { }

        AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetRecallPosition().GetPositionY()")
        operator float() const;

    private:
        Player& _owner;
    };

    template <>
    struct RecallProxy<RecallField::Z>
    {
        explicit RecallProxy(Player& owner) : _owner(owner) { }

        AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetRecallPosition().GetPositionZ()")
        operator float() const;

    private:
        Player& _owner;
    };

    template <>
    struct RecallProxy<RecallField::O>
    {
        explicit RecallProxy(Player& owner) : _owner(owner) { }

        AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetRecallPosition().GetOrientation()")
        operator float() const;

    private:
        Player& _owner;
    };
}

#define AC_PLAYER_MOVEMENT_COMPAT_MEMBERS \
    /* Teleport */ \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("TeleportTo") \
    bool TeleportTo(uint32 mapid, float x, float y, float z, float orientation, uint32 options = 0, Unit* target = nullptr, bool newInstance = false, uint32 instanceId = 0); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("TeleportTo") \
    bool TeleportTo(WorldLocation const& loc, uint32 options = 0, Unit* target = nullptr, uint32 instanceId = 0); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("TeleportToEntryPoint") \
    bool TeleportToEntryPoint(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetTeleportDest") \
    WorldLocation& GetTeleportDest(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetTeleportDest") \
    [[nodiscard]] WorldLocation const& GetTeleportDest() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetTeleportDestInstanceId") \
    [[nodiscard]] uint32 GetTeleportDestInstanceId() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsBeingTeleported") \
    [[nodiscard]] bool IsBeingTeleported() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsBeingTeleportedNear") \
    [[nodiscard]] bool IsBeingTeleportedNear() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsBeingTeleportedFar") \
    [[nodiscard]] bool IsBeingTeleportedFar() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetSemaphoreTeleportNear") \
    void SetSemaphoreTeleportNear(time_t tm); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetSemaphoreTeleportFar") \
    void SetSemaphoreTeleportFar(time_t tm); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetSemaphoreTeleportNear") \
    [[nodiscard]] time_t GetSemaphoreTeleportNear() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetSemaphoreTeleportFar") \
    [[nodiscard]] time_t GetSemaphoreTeleportFar() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("MustDelayTeleport") \
    [[nodiscard]] bool MustDelayTeleport() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetMustDelayTeleport") \
    void SetMustDelayTeleport(bool setting); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("HasDelayedTeleport") \
    [[nodiscard]] bool HasDelayedTeleport() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetHasDelayedTeleport") \
    void SetHasDelayedTeleport(bool setting); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetMapChangeOrderCounter") \
    void SetMapChangeOrderCounter(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetMapChangeOrderCounter") \
    [[nodiscard]] uint32 GetMapChangeOrderCounter() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetNearTeleportAckCounter") \
    [[nodiscard]] uint32 GetNearTeleportAckCounter() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("UpdateNearTeleportTimeout") \
    void UpdateNearTeleportTimeout(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsAwaitingTeleportAck") \
    [[nodiscard]] bool IsAwaitingTeleportAck() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsNearTeleportAckOverdue") \
    [[nodiscard]] bool IsNearTeleportAckOverdue() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetNearTeleportAckOverdue") \
    void SetNearTeleportAckOverdue(bool overdue); \
    /* Whether the next position jump or knockback of the client is expected */ \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("CanTeleport") \
    [[nodiscard]] bool CanTeleport() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetCanTeleport") \
    void SetCanTeleport(bool value); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("CanKnockback") \
    [[nodiscard]] bool CanKnockback() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetCanKnockback") \
    void SetCanKnockback(bool value); \
    /* Summon offers */ \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetSummonPoint") \
    void SetSummonPoint(WorldObject const* summoner, uint32 delay = 0, bool asSpectator = false); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsSummonAsSpectator") \
    [[nodiscard]] bool IsSummonAsSpectator() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetSummonAsSpectator") \
    void SetSummonAsSpectator(bool on); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SummonIfPossible") \
    void SummonIfPossible(bool agree, ObjectGuid summoner_guid); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("CancelSummonTo") \
    void CancelSummonTo(uint32 mapId, uint32 instanceId); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetSummonExpireTimer") \
    [[nodiscard]] time_t GetSummonExpireTimer() const; \
    /* Recall position */ \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SaveRecallPosition") \
    void SaveRecallPosition(); \
    PlayerMovementCompat::RecallProxy<PlayerMovementCompat::RecallField::Map> m_recallMap{ *this }; \
    PlayerMovementCompat::RecallProxy<PlayerMovementCompat::RecallField::X> m_recallX{ *this }; \
    PlayerMovementCompat::RecallProxy<PlayerMovementCompat::RecallField::Y> m_recallY{ *this }; \
    PlayerMovementCompat::RecallProxy<PlayerMovementCompat::RecallField::Z> m_recallZ{ *this }; \
    PlayerMovementCompat::RecallProxy<PlayerMovementCompat::RecallField::O> m_recallO{ *this }; \
    /* Falls */ \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsFallingByClient") \
    [[nodiscard]] bool IsFallingByClient() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetFallInformation") \
    void SetFallInformation(uint32 time, float z); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("UpdateFallInformationIfNeed") \
    void UpdateFallInformationIfNeed(MovementInfo const& minfo, uint16 opcode); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("HandleFall") \
    void HandleFall(MovementInfo const& movementInfo); \
    /* Movement changes sent to the client that it has to acknowledge */ \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsExpectingChangeTransport") \
    [[nodiscard]] bool IsExpectingChangeTransport() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetExpectingChangeTransport") \
    void SetExpectingChangeTransport(bool state); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetPendingFlightChange") \
    [[nodiscard]] uint32 GetPendingFlightChange() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetPendingFlightChange") \
    void SetPendingFlightChange(uint32 counter); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("GetPendingCanFlyResync") \
    [[nodiscard]] Optional<bool> GetPendingCanFlyResync() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetPendingCanFlyResync") \
    void SetPendingCanFlyResync(bool enable); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("ClearPendingCanFlyResync") \
    void ClearPendingCanFlyResync(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("ResyncCanFlyToClient") \
    void ResyncCanFlyToClient(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("OnMoveRootSent") \
    void OnMoveRootSent(bool apply, Optional<uint32> counter); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("OnMoveRootAcked") \
    void OnMoveRootAcked(bool pendingLanding); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("OnKnockbackSent") \
    void OnKnockbackSent(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("OnMoveLanding") \
    void OnMoveLanding(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("MatchesPendingRoot") \
    [[nodiscard]] bool MatchesPendingRoot(uint32 counter) const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("MatchesPendingUnroot") \
    [[nodiscard]] bool MatchesPendingUnroot(uint32 counter) const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("ClearPendingUnroot") \
    void ClearPendingUnroot(); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("SetPendingKnockback") \
    void SetPendingKnockback(Optional<uint32> counter); \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("MatchesPendingKnockback") \
    [[nodiscard]] bool MatchesPendingKnockback(uint32 counter) const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("IsRootEnforced") \
    [[nodiscard]] bool IsRootEnforced() const; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("NEAR_TELEPORT_ACK_TIMEOUT") \
    static constexpr time_t NEAR_TELEPORT_ACK_TIMEOUT = 10; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("ROOT_ACK_GRACE_MS") \
    static constexpr uint32 ROOT_ACK_GRACE_MS = 1000; \
    AC_PLAYER_MOVEMENT_COMPAT_DEPRECATED("ROOT_LANDING_GRACE_MS") \
    static constexpr uint32 ROOT_LANDING_GRACE_MS = 5000;

#endif // ACORE_PLAYER_MOVEMENT_COMPAT_H
