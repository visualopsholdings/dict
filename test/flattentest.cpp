/*
  flattentest.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 14-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/dict
*/


#include "dict.hpp"

#define BOOST_AUTO_TEST_MAIN
#include <boost/test/unit_test.hpp>

using namespace std;
using namespace vops;

BOOST_AUTO_TEST_CASE( simple )
{
  cout << "=== simple ===" << endl;
  
  string tracy = "667d0baedfb1ed18430d8ed3";
  string leanne = "667d0baedfb1ed18430d8ed4";
  string team1 = "667d0bae39ae84d0890a2141";
  DictV empty;
  auto dict = dictO({
    { "accesses", DictV{
      dictO({ 
        { "name", "view" }, 
        { "groups", empty },
        { "users", DictV{ tracy, leanne } }
        }),
      dictO({ 
        { "name", "edit" }, 
        { "groups", empty },
        { "users", DictV{ tracy } }
        }),
      dictO({ 
        { "name", "exec" }, 
        { "groups", DictV{ team1 } },
        { "users", DictV{ tracy } }
        })
      } 
    }
  });
//  cout << Dict::toString(dict, true) << endl;
   
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
//   for (auto [k, v]: keys) {
//     cout << k << ": " << v << endl;
//   }
  BOOST_CHECK_EQUAL(keys.size(), 8);
  
  BOOST_CHECK(get<0>(keys[0]) == "accesses[0]name");
  BOOST_CHECK(get<1>(keys[0]) == "view");

  BOOST_CHECK(get<0>(keys[1]) == "accesses[0]users[0]");
  BOOST_CHECK(get<1>(keys[1]) == "667d0baedfb1ed18430d8ed3");

  BOOST_CHECK(get<0>(keys[2]) == "accesses[0]users[1]");
  BOOST_CHECK(get<1>(keys[2]) == "667d0baedfb1ed18430d8ed4");

  BOOST_CHECK(get<0>(keys[3]) == "accesses[1]name");
  BOOST_CHECK(get<1>(keys[3]) == "edit");

  BOOST_CHECK(get<0>(keys[4]) == "accesses[1]users[0]");
  BOOST_CHECK(get<1>(keys[4]) == "667d0baedfb1ed18430d8ed3");

  BOOST_CHECK(get<0>(keys[5]) == "accesses[2]groups[0]");
  BOOST_CHECK(get<1>(keys[5]) == "667d0bae39ae84d0890a2141");

  BOOST_CHECK(get<0>(keys[6]) == "accesses[2]name");
  BOOST_CHECK(get<1>(keys[6]) == "exec");

  BOOST_CHECK(get<0>(keys[7]) == "accesses[2]users[0]");
  BOOST_CHECK(get<1>(keys[7]) == "667d0baedfb1ed18430d8ed3");
  
  DictO newobj;
  Dict::unFlatten(keys, &newobj);
//  cout << Dict::toString(newobj, true) << endl;

  auto accesses = Dict(newobj).object("accesses");
  BOOST_CHECK_EQUAL(accesses.vector(0).object("name").string(), "view");
  BOOST_CHECK_EQUAL(accesses.vector(0).object("users").vector(0).string(), "667d0baedfb1ed18430d8ed3");
  BOOST_CHECK_EQUAL(accesses.vector(0).object("users").vector(1).string(), "667d0baedfb1ed18430d8ed4");
  BOOST_CHECK_EQUAL(accesses.vector(1).object("name").string(), "edit");
  BOOST_CHECK_EQUAL(accesses.vector(1).object("users").vector(0).string(), "667d0baedfb1ed18430d8ed3");
  BOOST_CHECK_EQUAL(accesses.vector(2).object("name").string(), "exec");
  BOOST_CHECK_EQUAL(accesses.vector(2).object("users").vector(0).string(), "667d0baedfb1ed18430d8ed3");
  BOOST_CHECK_EQUAL(accesses.vector(2).object("groups").vector(0).string(), "667d0bae39ae84d0890a2141");
  
}

// suggested by Qwen 2.5 but not quite the right syntax.
// BOOST_AUTO_TEST_CASE(EmptyDictionary) {
//     DictO input = {};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened.empty());
// }
// 
// BOOST_AUTO_TEST_CASE(SingleValue) {
//     DictO input = {{"a", 1}};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened["a"] == "1");
// }
// 
// BOOST_AUTO_TEST_CASE(NestedDictionary) {
//     DictO input = {{"a", {{"b", 2}, {"c", {{"d", 3}}}}}};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened["a.b"] == "2");
//     BOOST_TEST(flattened["a.c.d"] == "3");
// }
// 
// BOOST_AUTO_TEST_CASE(MixedDataTypes) {
//     DictO input = {{"a", 1}, {"b", "hello"}, {"c", {{"d", true}}}, {"e", {4, 5}}};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened["a"] == "1");
//     BOOST_TEST(flattened["b"] == "hello");
//     BOOST_TEST(flattened["c.d"] == "true");
//     BOOST_TEST(flattened["e.0"] == "4");
//     BOOST_TEST(flattened["e.1"] == "5");
// }
// 
// BOOST_AUTO_TEST_CASE(VectorsWithMixedDataTypes) {
//   DictO input = dictO({
//     { "a", DictV{1, 2, "three"} }, 
//     { "b", DictV{
//       "four", 
//       "five",
//       dictO({
//         {"six", 7}
//       })
//       }
//     }
//     });
// //  DictO input = {{"a", {1, 2, "three"}}, {"b", {"four", "five", {{"six", 7}}}}};
//   Dict::flattenKeysType flattened;
//   Dict::flatten(input, &flattened);
//   
//   BOOST_TEST(flattened["a.0"] == "1");
//   BOOST_TEST(flattened["a.1"] == "2");
//   BOOST_TEST(flattened["a.2"] == "three");
//   BOOST_TEST(flattened["b.0"] == "four");
//   BOOST_TEST(flattend["b.1"] == "five");
//   BOOST_TEST(flattened["b.2.six"] == "7");
// }
// 
// BOOST_AUTO_TEST_CASE(EmptyVector) {
//     DictO input = {{"a", {}}};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened["a.0"] == "");
// }
// 
// BOOST_AUTO_TEST_CASE(DeepNestedDictionary) {
//     DictO input = {{"a", {{"b", {{"c", {{"d", {{"e", 8}}}}}}}}}};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened["a.b.c.d.e"] == "8");
// }
// 
// BOOST_AUTO_TEST_CASE(InvalidIndices) {
//     DictO input = {{"a", {1, 2, 3}}, {"b", {{"c", "four"}, {"d", [5]}}}};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened["a.0"] == "1");
//     BOOST_TEST(flattened["a.1"] == "2");
//     BOOST_TEST(flattened["a.2"] == "3");
//     BOOST_TEST(flattened["b.c"] == "four");
// }
// 
// BOOST_AUTO_TEST_CASE(DuplicateKeys) {
//     DictO input = {{"a", 1}, {"b", [2, 3]}, {"c", {{"d", 4}}}, {"e", 1}};
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened["a"] == "1");
//     BOOST_TEST(flattened["b.0"] == "2");
//     BOOST_TEST(flattened["b.1"] == "3");
//     BOOST_TEST(flattened["c.d"] == "4");
//     BOOST_TEST(flattened["e"] == "1");
// }
