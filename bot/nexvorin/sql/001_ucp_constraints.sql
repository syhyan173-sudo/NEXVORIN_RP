-- ========================================================
-- Hardening index untuk bot UCP Nexvorin Roleplay
-- Jalankan sekali setelah memastikan tidak ada data duplikat.
--
-- Cek duplikat:
--   SELECT UCP, COUNT(*) AS total FROM player_ucp GROUP BY UCP HAVING COUNT(*) > 1;
--   SELECT ucp, COUNT(*) AS total FROM whitelists GROUP BY ucp HAVING COUNT(*) > 1;
-- ========================================================

ALTER TABLE `player_ucp`
  ADD UNIQUE KEY `uq_player_ucp_ucp` (`UCP`);

ALTER TABLE `whitelists`
  ADD UNIQUE KEY `uq_whitelists_ucp` (`ucp`);

ALTER TABLE `whitelists`
  ADD KEY `idx_whitelists_discordid` (`discordid`);
