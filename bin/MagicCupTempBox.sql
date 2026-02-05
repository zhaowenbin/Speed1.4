/*
 Navicat Premium Data Transfer

 Source Server         : Player
 Source Server Type    : SQLite
 Source Server Version : 3035005
 Source Schema         : main

 Target Server Type    : SQLite
 Target Server Version : 3035005
 File Encoding         : 65001

 Date: 05/12/2023 22:54:42
*/

PRAGMA foreign_keys = false;

-- ----------------------------
-- Table structure for MagicCupTempBox
-- ----------------------------
DROP TABLE IF EXISTS "MagicCupTempBox";
CREATE TABLE "MagicCupTempBox" (
  "Uin" integer,
  "ItemID" INTEGER,
  "ItemNum" INTEGER,
  "AvailPeriod" integer,
  "ItemType" integer
);

-- ----------------------------
-- Records of MagicCupTempBox
-- ----------------------------
INSERT INTO "MagicCupTempBox" VALUES (10001, 12379, 5, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12383, 18, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12380, 8, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12385, 8, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12381, 11, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12378, 14, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12382, 8, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 17919, 1, 0, 2);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12377, 12, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12384, 8, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 62787, 13, 0, 0);
INSERT INTO "MagicCupTempBox" VALUES (10001, 12376, 5, 0, 0);

-- ----------------------------
-- Indexes structure for table MagicCupTempBox
-- ----------------------------
CREATE INDEX "MagicCupIndex"
ON "MagicCupTempBox" (
  "Uin" ASC,
  "ItemID" ASC
);

PRAGMA foreign_keys = true;
