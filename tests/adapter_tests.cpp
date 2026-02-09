#include <gtest/gtest.h>
#include <vector>
#include <algorithm>
#include <map>
#include <string>

#include "lib/adapter.h"

TEST(TransformTests, Out) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  auto temp = vec | transform([](int i){return i * i;});
  for (auto i = temp.begin(); i != temp.end(); ++i) {
    result.push_back(*i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 4);
  EXPECT_EQ(result[2], 9);
}

TEST(TransformTests, In) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  auto temp = vec | transform([](int i){return i * i;});
  for (auto i = temp.begin(); i != temp.end(); ++i) {
    result.push_back(*i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 4);
  EXPECT_EQ(result[2], 9);
}

TEST(TransformTests, RangeForOut) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  for (auto i: vec | transform([](int i){return i * i;})) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 4);
  EXPECT_EQ(result[2], 9);
}

TEST(TransformTests, RangeForIn) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  for (auto i: vec | transform([](int i){return i * i;})) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 4);
  EXPECT_EQ(result[2], 9);
}

TEST(TransformTests, SeveralRangeForIn) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  for (auto i: vec | transform([](int i){return i * i;}) | transform([](int i){return i * i;})) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 16);
  EXPECT_EQ(result[2], 81);
}

TEST(FilterTests, Out) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  auto temp = vec | filter([](int i){return i % 2;});
  for (auto i = temp.begin(); i != temp.end(); ++i) {
    result.push_back(*i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 3);
  EXPECT_EQ(result[2], 5);
}


TEST(FilterTests, RangeForOut) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  for (auto i: vec | filter([](int i){return i % 2;})) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 3);
  EXPECT_EQ(result[2], 5);
}

TEST(FilterTests, RangeForIn) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  for (auto i: vec | filter([](int i){return !(i % 2);})) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 2);
  EXPECT_EQ(result[1], 4);
  EXPECT_EQ(result[2], 6);
}

TEST(FilterTests, SeveralRangeForIn) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  for (auto i: vec | filter([](int i){return !(i % 2);}) | filter([](int i){return !(i % 3);})) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 1);
  EXPECT_EQ(result[0], 6);
}

TEST(TakeTests, Out) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  auto temp = vec | take(2);
  for (auto i = temp.begin(); i != temp.end(); ++i) {
    result.push_back(*i);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
}

TEST(TakeTests, RangeForOut) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  for (auto i: vec | take(2)) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
}

TEST(TakeTests, RangeForIn) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  for (auto i: vec | take(2)) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
}

TEST(TakeTests, SeveralRangeForIn) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  for (auto i: vec | take(4) | take(2)) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
}

TEST(DropTests, SeveralRangeForIn) {
  std::vector<int> vec{1,2,3,4,5,6};

  std::vector<int> result;
  for (auto i: vec | drop(2) | drop(2)) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], 5);
  EXPECT_EQ(result[1], 6);
}

TEST(ReverseTests, Out) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  auto temp = vec | reverse();
  for (auto i = temp.begin(); i != temp.end(); ++i) {
    result.push_back(*i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 3);
  EXPECT_EQ(result[1], 2);
  EXPECT_EQ(result[2], 1);
}

TEST(ReverseTests, RangeForIn) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  for (auto i: vec | reverse()) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 3);
  EXPECT_EQ(result[1], 2);
  EXPECT_EQ(result[2], 1);
}

TEST(ReverseTests, SeveralRangeForIn) {
  std::vector<int> vec{1,2,3};

  std::vector<int> result;
  for (auto i: vec | reverse() | reverse()) {
    result.push_back(i);
  }

  ASSERT_EQ(result.size(), 3);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
  EXPECT_EQ(result[2], 3);
}

TEST(KeysTests, Out) {
  std::map<std::string, int> v;
  v["aa"] = 1;
  v["bb"] = 2;

  std::vector<std::string> result;
  auto temp = v | keys();
  for (auto i = temp.begin(); i != temp.end(); ++i) {
    result.push_back(*i);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], "aa");
  EXPECT_EQ(result[1], "bb");
}

TEST(KeysTests, RangesOut) {
  std::map<std::string, int> v;
  v["aa"] = 1;
  v["bb"] = 2;

  std::vector<std::string> result;
  for (auto str : v | keys()) {
    result.push_back(str);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], "aa");
  EXPECT_EQ(result[1], "bb");
}

TEST(ValuesTests, Out) {
  std::map<std::string, int> v;
  v["aa"] = 1;
  v["bb"] = 2;

  std::vector<int> result;
  auto temp = v | values();
  for (auto i = temp.begin(); i != temp.end(); ++i) {
    result.push_back(*i);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
}

TEST(ValuesTests, RangesOut) {
  std::map<std::string, int> v;
  v["aa"] = 1;
  v["bb"] = 2;

  std::vector<int> result;
  for (auto num : v | values()) {
    result.push_back(num);
  }

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], 1);
  EXPECT_EQ(result[1], 2);
}