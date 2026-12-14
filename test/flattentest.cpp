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
  BOOST_CHECK_EQUAL(keys.size(), 10);

  auto i=0;
  BOOST_CHECK(get<0>(keys[i]) == "accesses[0]groups");
  BOOST_CHECK(get<1>(keys[i++]) == "[]");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[0]name");
  BOOST_CHECK(get<1>(keys[i++]) == "view");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[0]users[0]");
  BOOST_CHECK(get<1>(keys[i++]) == "667d0baedfb1ed18430d8ed3");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[0]users[1]");
  BOOST_CHECK(get<1>(keys[i++]) == "667d0baedfb1ed18430d8ed4");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[1]groups");
  BOOST_CHECK(get<1>(keys[i++]) == "[]");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[1]name");
  BOOST_CHECK(get<1>(keys[i++]) == "edit");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[1]users[0]");
  BOOST_CHECK(get<1>(keys[i++]) == "667d0baedfb1ed18430d8ed3");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[2]groups[0]");
  BOOST_CHECK(get<1>(keys[i++]) == "667d0bae39ae84d0890a2141");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[2]name");
  BOOST_CHECK(get<1>(keys[i++]) == "exec");

  BOOST_CHECK(get<0>(keys[i]) == "accesses[2]users[0]");
  BOOST_CHECK(get<1>(keys[i++]) == "667d0baedfb1ed18430d8ed3");

  DictO newobj;
  Dict::unFlatten(keys, &newobj);
  cout << Dict::toString(newobj, true) << endl;

  auto accesses = Dict(newobj).object("accesses");
  BOOST_CHECK_EQUAL(accesses.vector(0).object("name").string(), "view");
  BOOST_CHECK_EQUAL(accesses.vector(0).object("groups").vector().size(), 0);
  BOOST_CHECK_EQUAL(accesses.vector(0).object("users").vector(0).string(), "667d0baedfb1ed18430d8ed3");
  BOOST_CHECK_EQUAL(accesses.vector(0).object("users").vector(1).string(), "667d0baedfb1ed18430d8ed4");
  BOOST_CHECK_EQUAL(accesses.vector(1).object("name").string(), "edit");
  BOOST_CHECK_EQUAL(accesses.vector(1).object("groups").vector().size(), 0);
  BOOST_CHECK_EQUAL(accesses.vector(1).object("users").vector(0).string(), "667d0baedfb1ed18430d8ed3");
  BOOST_CHECK_EQUAL(accesses.vector(2).object("name").string(), "exec");
  BOOST_CHECK_EQUAL(accesses.vector(2).object("users").vector(0).string(), "667d0baedfb1ed18430d8ed3");
  BOOST_CHECK_EQUAL(accesses.vector(2).object("groups").vector(0).string(), "667d0bae39ae84d0890a2141");
  
}

// suggested by Qwen 2.5 but not quite the right syntax.
// syntax of tests were manually fixed.

BOOST_AUTO_TEST_CASE( EmptyDictionary ) {

  DictO input = DictO();
  Dict::flattenKeysType flattened;
  Dict::flatten(input, &flattened);
  
  BOOST_TEST(flattened.empty());
  
}

BOOST_AUTO_TEST_CASE( SingleValue ) {

  DictO input = dictO({
    {"a", 1 }
  });
  Dict::flattenKeysType flattened;
  Dict::flatten(input, &flattened);
  
  BOOST_TEST(flattened.size() == 1);
  BOOST_TEST(flattened[0].first == "a");
  BOOST_TEST(flattened[0].second == "1");
    
}

// BOOST_AUTO_TEST_CASE(NestedDictionary) {
//     DictO input = dictO({{"a", {dictO({{"b", 2}, {"c", {dictO({{"d", 3}})}}})}}});
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened.size() == 3);
//     BOOST_TEST(flattened[0].first == "a.b");
//     BOOST_TEST(flattened[0].second == "2");
//     BOOST_TEST(flattened[1].first == "a.c.d");
//     BOOST_TEST(flattened[1].second == "3");
// }

// BOOST_AUTO_TEST_CASE(MixedDataTypes) {
//     DictO input = dictO({
//       {"a", 1}, 
//       {"b", "hello"}, 
//       {"c", dictO({
//         {"d", true}
//         })
//       }, 
//       {"e", DictV{4, 5}}
//       });
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened.size() == 5);
//     BOOST_TEST(flattened[0].first == "a");
//     BOOST_TEST(flattened[0].second == "1");
//     BOOST_TEST(flattened[1].first == "b");
//     BOOST_TEST(flattened[1].second == "hello");
//     BOOST_TEST(flattened[2].first == "c.d");
//     BOOST_TEST(flattened[2].second == "true");
//     BOOST_TEST(flattened[3].first == "e.0");
//     BOOST_TEST(flattened[3].second == "4");
//     BOOST_TEST(flattened[4].first == "e.1");
//     BOOST_TEST(flattened[4].second == "5");
// }

// BOOST_AUTO_TEST_CASE(VectorsWithMixedDataTypes) {
//     DictO input = dictO({
//         { "a", DictV{1, 2, "three"} }, 
//         { "b", DictV{
//           "four", 
//           "five",
//           dictO({
//             {"six", 7}
//           })
//         }}
//     });
//     
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened.size() == 6);
//     BOOST_TEST(flattened[0].first == "a.0");
//     BOOST_TEST(flattened[0].second == "1");
//     BOOST_TEST(flattened[1].first == "a.1");
//     BOOST_TEST(flattened[1].second == "2");
//     BOOST_TEST(flattened[2].first == "a.2");
//     BOOST_TEST(flattened[2].second == "three");
//     BOOST_TEST(flattened[3].first == "b.0");
//     BOOST_TEST(flattened[3].second == "four");
//     BOOST_TEST(flattened[4].first == "b.1");
//     BOOST_TEST(flattened[4].second == "five");
//     BOOST_TEST(flattened[5].first == "b.2.six");
//     BOOST_TEST(flattened[5].second == "7");
// }

BOOST_AUTO_TEST_CASE(EmptyVector) {

    DictO input = dictO({
      { "a", DictV{} }
    });
    Dict::flattenKeysType flattened;
    Dict::flatten(input, &flattened);
    
    // we work with empty vectors.
    BOOST_TEST(flattened.size() == 1);
    
}

// BOOST_AUTO_TEST_CASE(DeepNestedDictionary) {
//     DictO input = dictO({
//       {"a", dictO({
//         {"b", dictO({
//           {"c", dictO({
//             {"d", dictO({
//               {"e", 8}
//             })}
//           })}
//         })}
//       })}
//     });
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened.size() == 1);
//     BOOST_TEST(flattened[0].first == "a.b.c.d.e");
//     BOOST_TEST(flattened[0].second == "8");
// }

// BOOST_AUTO_TEST_CASE(InvalidIndices) {
//     DictO input = dictO({
//       { "a", DictV{1, 2, 3} }, 
//       { "b", dictO({
//         {"c", "four"}
//       })}
//     });
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened.size() == 5);
//     BOOST_TEST(flattened[0].first == "a.0");
//     BOOST_TEST(flattened[0].second == "1");
//     BOOST_TEST(flattened[1].first == "a.1");
//     BOOST_TEST(flattened[1].second == "2");
//     BOOST_TEST(flattened[2].first == "a.2");
//     BOOST_TEST(flattened[2].second == "3");
//     BOOST_TEST(flattened[3].first == "b.c");
//     BOOST_TEST(flattened[3].second == "four");
// }

// BOOST_AUTO_TEST_CASE(DuplicateKeys) {
//     DictO input = dictO({{"a", 1}, {"b", DictV{2, 3}}, {"c", {dictO({{"d", 4}})}}, {"e", 1}});
//     Dict::flattenKeysType flattened;
//     Dict::flatten(input, &flattened);
//     
//     BOOST_TEST(flattened.size() == 5);
//     BOOST_TEST(flattened[0].first == "a");
//     BOOST_TEST(flattened[0].second == "1");
//     BOOST_TEST(flattened[1].first == "b.0");
//     BOOST_TEST(flattened[1].second == "2");
//     BOOST_TEST(flattened[2].first == "b.1");
//     BOOST_TEST(flattened[2].second == "3");
//     BOOST_TEST(flattened[3].first == "c.d");
//     BOOST_TEST(flattened[3].second == "4");
//     BOOST_TEST(flattened[4].first == "e");
//     BOOST_TEST(flattened[4].second == "1");
// }
