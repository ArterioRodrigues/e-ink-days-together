#pragma once
#include "pch.h"

struct OnBoardDataImage {
  String id;
  String path;
  int width;
  int height;
  String format;
};

struct OnBoardData {
  int version;
  std::vector<String> notes;
  std::vector<std::vector<String>> movies;
  String nextVisitDate;
  String firstDate;
  std::vector<OnBoardDataImage> images;
};

OnBoardData getData();
void dumpData(const OnBoardData &data);