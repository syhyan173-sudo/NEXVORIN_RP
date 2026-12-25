-- Migration: Custom Character Clothes Persistence
-- Safe to run multiple times (idempotent CREATE TABLE IF NOT EXISTS).
-- Does not alter existing `player_characters` or `player_clothes` tables.

CREATE TABLE IF NOT EXISTS `player_custom_char` (
  `pID` int(11) NOT NULL,
  `skin` smallint(5) unsigned NOT NULL DEFAULT 7,
  `tone` tinyint(3) unsigned NOT NULL DEFAULT 1,
  `hair_color_idx` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `cop_shirt_style` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `cop_shirt_tex` tinyint(3) unsigned NOT NULL DEFAULT 1,
  `cop_pants_style` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `cop_pants_tex` tinyint(3) unsigned NOT NULL DEFAULT 1,
  `cop_boot` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `cop_hat_style` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `cop_hat_tex` tinyint(3) unsigned NOT NULL DEFAULT 1,
  `cop_vest_style` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `cop_vest_tex` tinyint(3) unsigned NOT NULL DEFAULT 1,
  `cop_belt` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `cop_corps` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `updated_at` timestamp NOT NULL DEFAULT current_timestamp() ON UPDATE current_timestamp(),
  PRIMARY KEY (`pID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- `color` uses signed INT(11) to round-trip 32-bit RGBA Pawn cells (e.g. -1 for 0xFFFFFFFF) safely in MySQL strict mode.
CREATE TABLE IF NOT EXISTS `player_custom_char_parts` (
  `pID` int(11) NOT NULL,
  `part_id` tinyint(3) unsigned NOT NULL,
  `style` smallint(5) unsigned NOT NULL DEFAULT 0,
  `tex` smallint(5) unsigned NOT NULL DEFAULT 0,
  `color` int(11) NOT NULL DEFAULT -1,
  PRIMARY KEY (`pID`, `part_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
