--
-- Random Lich King Normal (dungeonId 261, maxLevel 80) uses quest 24790
-- ("Daily Normal Random (1st)") for the first run of the day and 24791
-- ("Daily Normal Random (Nth)") for repeat runs. Give both 2 Emblems of Triumph
-- and 1 Emblem of Frost, without changing the repeat quest's reduced XP/money
-- or the first/other quest split in lfg_dungeon_rewards.
UPDATE `quest_template` SET
    `RewardItem1` = 47241, `RewardAmount1` = 2, -- Emblem of Triumph
    `RewardItem2` = 49426, `RewardAmount2` = 1  -- Emblem of Frost
WHERE `ID` IN (24790, 24791);
