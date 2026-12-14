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
    { "a", 1 }
  });
  Dict::flattenKeysType flattened;
  Dict::flatten(input, &flattened);
  
  BOOST_TEST(flattened.size() == 1);
  BOOST_TEST(flattened[0].first == "a");
  BOOST_TEST(flattened[0].second == "1");
    
}

BOOST_AUTO_TEST_CASE(EmptyVector) {

  DictO input = dictO({
    { "a", DictV{} }
  });
  Dict::flattenKeysType flattened;
  Dict::flatten(input, &flattened);
  
  // we work with empty vectors.
  BOOST_TEST(flattened.size() == 1);
    
}

// Additional test cases for enhanced coverage

// BOOST_AUTO_TEST_CASE( NestedObjects ) {
//   cout << "=== NestedObjects ===" << endl;
//   
//   auto dict = dictO({
//     { "user", dictO({
//       { "profile", dictO({
//         { "name", "John" },
//         { "age", 30 }
//       })},
//       { "settings", dictO({
//         { "theme", "dark" },
//         { "notifications", true }
//       })}
//     })}});
//   
//   Dict::flattenKeysType keys;
//   Dict::flatten(dict, &keys);
//   
//   BOOST_CHECK_EQUAL(keys.size(), 4);
//   
//   // Check that all paths are correctly flattened
//   bool foundName = false;
//   bool foundAge = false;
//   bool foundTheme = false;
//   bool foundNotifications = false;
//   
//   for (const auto& [key, value] : keys) {
//     if (key == "user.profile.name") {
//       BOOST_CHECK_EQUAL(value, "John");
//       foundName = true;
//     } else if (key == "user.profile.age") {
//       BOOST_CHECK_EQUAL(value, "30");
//       foundAge = true;
//     } else if (key == "user.settings.theme") {
//       BOOST_CHECK_EQUAL(value, "dark");
//       foundTheme = true;
//     } else if (key == "user.settings.notifications") {
//       BOOST_CHECK_EQUAL(value, "true");
//       foundNotifications = true;
//     }
//   }
//   
//   BOOST_CHECK(foundName);
//   BOOST_CHECK(foundAge);
//   BOOST_CHECK(foundTheme);
//   BOOST_CHECK(foundNotifications);
// }

BOOST_AUTO_TEST_CASE( MixedTypesWithSpecialChars ) {
  cout << "=== MixedTypesWithSpecialChars ===" << endl;
  
  auto dict = dictO({
    { "special.key", "value with dots" },
    { "array", DictV{ "item1", "item2" } },
    { "nested", dictO({
      { "escaped\"quotes", "value" },
      { "with/slashes", "path" }
    })}
  });
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // Should handle special characters properly
  BOOST_CHECK(keys.size() >= 3); // At least 3 entries
}

// BOOST_AUTO_TEST_CASE( ComplexNestedStructure ) {
//   cout << "=== ComplexNestedStructure ===" << endl;
//   
//   auto dict = dictO({
//     { "data", dictO({
//       { "items", DictV{
//         dictO({
//           { "id", 1 },
//           { "properties", dictO({
//             { "name", "Item1" },
//             { "tags", DictV{ "tag1", "tag2" } }
//           })},
//           { "metadata", dictO({
//             { "created", "2023-01-01" },
//             { "updated", "2023-01-02" }
//           })}
//         }),
//         dictO({
//           { "id", 2 },
//           { "properties", dictO({
//             { "name", "Item2" },
//             { "tags", DictV{ "tag3" } }
//           })},
//           { "metadata", dictO({
//             { "created", "2023-01-03" },
//             { "updated", "2023-01-04" }
//           })}
//         })
//       }}
//     })}
//   });
//   
//   Dict::flattenKeysType keys;
//   Dict::flatten(dict, &keys);
//   
//   // Verify that the flattened structure has all expected keys
//   BOOST_CHECK(keys.size() >= 10); // Should have many flattened keys
//   
//   // Test round-trip
//   DictO restored;
//   Dict::unFlatten(keys, &restored);
//   
//   // Verify that the original structure can be reconstructed
//   auto items = Dict(restored).object("data").object("items");
//   BOOST_CHECK_EQUAL(items.vector(0).object("id").num(), 1);
//   BOOST_CHECK_EQUAL(items.vector(1).object("id").num(), 2);
// }

// BOOST_AUTO_TEST_CASE( EmptyVectorsAndObjects ) {
//   cout << "=== EmptyVectorsAndObjects ===" << endl;
//   
//   auto dict = dictO({
//     { "emptyVector", DictV{} },
//     { "emptyObject", dictO({}) },
//     { "nested", dictO({
//       { "empty", DictV{} },
//       { "value", "test" }
//     })}
//   });
//   
//   Dict::flattenKeysType keys;
//   Dict::flatten(dict, &keys);
//   
//   BOOST_CHECK_EQUAL(keys.size(), 2); // Should only have the value and the nested value
//   
//   // Test round-trip
//   DictO restored;
//   Dict::unFlatten(keys, &restored);
//   
//   BOOST_CHECK(Dict(restored).object("emptyVector").vector().size() == 0);
// }

// BOOST_AUTO_TEST_CASE( StringValuesWithSpecialContent ) {
//   cout << "=== StringValuesWithSpecialContent ===" << endl;
//   
//   auto dict = dictO({
//     { "jsonString", "{\"key\": \"value\"}" },
//     { "multiline", "line1\nline2\nline3" },
//     { "escapedChars", "quote: \" and backslash: \\" },
//     { "number", 42 }
//   });
//   
//   Dict::flattenKeysType keys;
//   Dict::flatten(dict, &keys);
//   
//   BOOST_CHECK_EQUAL(keys.size(), 4);
//   
//   // Test that round-trip preserves content
//   DictO restored;
//   Dict::unFlatten(keys, &restored);
//   
//   auto jsonStr = Dict(restored).object("jsonString").string();
//   BOOST_CHECK_EQUAL(jsonStr, "{\"key\": \"value\"}");
//   
//   auto num = Dict(restored).object("number").num();
//   BOOST_CHECK_EQUAL(num, 42);
// }

// BOOST_AUTO_TEST_CASE( DeeplyNestedStructure ) {
//   cout << "=== DeeplyNestedStructure ===" << endl;
//   
//   auto dict = dictO({
//     { "level1", dictO({
//       { "level2", dictO({
//         { "level3", dictO({
//           { "level4", dictO({
//             { "data", "deep_value" }
//           })}
//         })}
//       })}
//     })}
//   });
//   
//   Dict::flattenKeysType keys;
//   Dict::flatten(dict, &keys);
//   
//   BOOST_CHECK_EQUAL(keys.size(), 1);
//   
//   // Verify the single flattened key
//   BOOST_CHECK_EQUAL(keys[0].first, "level1.level2.level3.level4.data");
//   BOOST_CHECK_EQUAL(keys[0].second, "deep_value");
//   
//   // Test round-trip
//   DictO restored;
//   Dict::unFlatten(keys, &restored);
//   
//   auto value = Dict(restored).object("level1").object("level2").object("level3").object("level4").object("data").string();
//   BOOST_CHECK_EQUAL(value, "deep_value");
// }

// BOOST_AUTO_TEST_CASE( RoundTripVerification ) {
//   cout << "=== RoundTripVerification ===" << endl;
//   
//   // Create a complex dictionary with various data types
//   auto original = dictO({
//     { "stringField", "Hello World" },
//     { "numberField", 123 },
//     { "boolField", true },
//     { "doubleField", 45.67 },
//     { "arrayField", DictV{ "a", "b", "c" } },
//     { "nestedObject", dictO({
//       { "innerString", "inner_value" },
//       { "innerNumber", 999 }
//     })},
//     { "emptyArray", DictV{} }
//   });
//   
//   // Flatten it
//   Dict::flattenKeysType keys;
//   Dict::flatten(original, &keys);
//   
//   // Unflatten it back
//   DictO restored;
//   Dict::unFlatten(keys, &restored);
//   
//   // Verify key fields are preserved
//   BOOST_CHECK_EQUAL(Dict(restored).object("stringField").string(), "Hello World");
//   BOOST_CHECK_EQUAL(Dict(restored).object("numberField").num(), 123);
//   BOOST_CHECK_EQUAL(Dict(restored).object("boolField").boolean(), true);
//   BOOST_CHECK_EQUAL(Dict(restored).object("doubleField").num(), 45.67);
//   BOOST_CHECK_EQUAL(Dict(restored).object("arrayField").vector().size(), 3);
//   BOOST_CHECK_EQUAL(Dict(restored).object("nestedObject").object("innerString").string(), "inner_value");
// }

BOOST_AUTO_TEST_CASE( EmptyKeys ) {
  cout << "=== EmptyKeys ===" << endl;
  
  auto dict = dictO({
    { "", "emptyKey" }, // Empty key
    { "valid", "validValue" }
  });
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // Should handle gracefully
  BOOST_CHECK(keys.size() >= 1);
  
  // Test round-trip
  DictO restored;
  Dict::unFlatten(keys, &restored);
}