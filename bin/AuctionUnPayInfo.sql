/*
 Navicat Premium Data Transfer

 Source Server         : Player
 Source Server Type    : SQLite
 Source Server Version : 3035005
 Source Schema         : main

 Target Server Type    : SQLite
 Target Server Version : 3035005
 File Encoding         : 65001

 Date: 23/12/2023 15:32:44
*/

PRAGMA foreign_keys = false;

-- ----------------------------
-- Table structure for AuctionUnPayInfo
-- ----------------------------
DROP TABLE IF EXISTS "AuctionUnPayInfo";
CREATE TABLE "AuctionUnPayInfo" (
  "BidUin" integer DEFAULT (0),
  "CommodityId" INTEGER NOT NULL DEFAULT (0),
  "BidPrice" integer DEFAULT (0),
  "ItemId" integer DEFAULT (0),
  "ItemAvailPeriod" integer DEFAULT (0),
  "ItemNumber" integer DEFAULT (0),
  PRIMARY KEY ("CommodityId")
);

-- ----------------------------
-- Records of AuctionUnPayInfo
-- ----------------------------
INSERT INTO "AuctionUnPayInfo" VALUES (10001, 0, 11000, 109563, -1, 1);

PRAGMA foreign_keys = true;
