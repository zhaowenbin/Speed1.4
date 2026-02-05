/*
 Navicat Premium Data Transfer

 Source Server         : Player
 Source Server Type    : SQLite
 Source Server Version : 3035005
 Source Schema         : main

 Target Server Type    : SQLite
 Target Server Version : 3035005
 File Encoding         : 65001

 Date: 23/12/2023 15:32:40
*/

PRAGMA foreign_keys = false;

-- ----------------------------
-- Table structure for AuctionInfo
-- ----------------------------
DROP TABLE IF EXISTS "AuctionInfo";
CREATE TABLE "AuctionInfo" (
  "BidUin" integer DEFAULT (0),
  "BidPrice" INTEGER DEFAULT (0),
  "BidNumber" integer DEFAULT (0),
  "CommodityId" INTEGER NOT NULL DEFAULT (0),
  PRIMARY KEY ("CommodityId")
);

-- ----------------------------
-- Records of AuctionInfo
-- ----------------------------

PRAGMA foreign_keys = true;
