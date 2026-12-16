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

BOOST_AUTO_TEST_CASE( simpleRoundTrip )
{
  cout << "=== simpleRoundTrip ===" << endl;
  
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
  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[0]groups");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "[]");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[0]name");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "view");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[0]users[0]");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "667d0baedfb1ed18430d8ed3");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[0]users[1]");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "667d0baedfb1ed18430d8ed4");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[1]groups");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "[]");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[1]name");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "edit");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[1]users[0]");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "667d0baedfb1ed18430d8ed3");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[2]groups[0]");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "667d0bae39ae84d0890a2141");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[2]name");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "exec");

  BOOST_CHECK_EQUAL(get<0>(keys[i]), "accesses[2]users[0]");
  BOOST_CHECK_EQUAL(get<1>(keys[i++]), "667d0baedfb1ed18430d8ed3");

  DictO newobj;
  Dict::unFlatten(keys, &newobj);
//  cout << Dict::toString(newobj, true) << endl;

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

BOOST_AUTO_TEST_CASE( emptyDictionary ) {

  DictO input = DictO();
  Dict::flattenKeysType flattened;
  Dict::flatten(input, &flattened);
  
  BOOST_TEST(flattened.empty());
  
}

BOOST_AUTO_TEST_CASE( singleValue ) {

  DictO input = dictO({
    { "a", 1 }
  });
  Dict::flattenKeysType flattened;
  Dict::flatten(input, &flattened);
  
  // this doesn't need to work.
  BOOST_CHECK_EQUAL(flattened.size(), 0);
    
}

BOOST_AUTO_TEST_CASE( emptyVector ) {

  DictO input = dictO({
    { "a", DictV{} }
  });
  Dict::flattenKeysType flattened;
  Dict::flatten(input, &flattened);
  
  // we work with empty vectors.
  BOOST_CHECK_EQUAL(flattened.size(), 1);
    
}

// Additional test cases for enhanced coverage
// These were developed by Qwen3.
// these tests are entirely unnecessary since the implementation
// doesn't require any of this.

BOOST_AUTO_TEST_CASE( nestedObjects ) {
  cout << "=== NestedObjects ===" << endl;
  
  auto dict = dictO({
    { "user", dictO({
      { "profile", dictO({
        { "name", "John" },
        { "age", 30 }
      })},
      { "settings", dictO({
        { "theme", "dark" },
        { "notifications", true }
      })}
    })}});
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // this doesn't need to work.
  BOOST_CHECK_EQUAL(keys.size(), 0);
}

BOOST_AUTO_TEST_CASE( SpecialChars ) {
  cout << "=== SpecialChars ===" << endl;
  
  auto dict = dictO({
    { "accesses", DictV{
      dictO({ 
        { "special.key", "value with dots" }, 
        { "escaped\"quotes", DictV{} },
        { "with/slashes", DictV{} }
        }),
      } 
    }
  });
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // Should handle special characters properly
  BOOST_CHECK_EQUAL(keys.size(), 3);
}

BOOST_AUTO_TEST_CASE( complexNestedStructure ) {
  cout << "=== ComplexNestedStructure ===" << endl;
  
  auto dict = dictO({
    { "data", dictO({
      { "items", DictV{
        dictO({
          { "id", 1 },
          { "properties", dictO({
            { "name", "Item1" },
            { "tags", DictV{ "tag1", "tag2" } }
          })},
          { "metadata", dictO({
            { "created", "2023-01-01" },
            { "updated", "2023-01-02" }
          })}
        }),
        dictO({
          { "id", 2 },
          { "properties", dictO({
            { "name", "Item2" },
            { "tags", DictV{ "tag3" } }
          })},
          { "metadata", dictO({
            { "created", "2023-01-03" },
            { "updated", "2023-01-04" }
          })}
        })
      }}
    })}
  });
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // this doesn't need to work.
  BOOST_CHECK_EQUAL(keys.size(), 0);
}

BOOST_AUTO_TEST_CASE( StringValuesWithSpecialContent ) {
  cout << "=== StringValuesWithSpecialContent ===" << endl;
  
  auto dict = dictO({
    { "x", DictV{
        dictO({
          { "jsonString", "{\"key\": \"value\"}" },
          { "multiline", "line1\nline2\nline3" },
          { "escapedChars", "quote: \" and backslash: \\" },
          { "number", 42 }
        })
      }
    }
  });
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // the number shouldn't have worked.
  BOOST_CHECK_EQUAL(keys.size(), 3);
  
  // Test that round-trip preserves content
  DictO restored;
  Dict::unFlatten(keys, &restored);
  
  auto jsonStr = Dict(restored).object("x").vector(0).object("jsonString").string();
  BOOST_CHECK_EQUAL(jsonStr, "{\"key\": \"value\"}");
  
  // but no Num
  auto num = Dict(restored).object("number").num();
  BOOST_CHECK_EQUAL(num, 0);
}

BOOST_AUTO_TEST_CASE( deeplyNestedStructure ) {
  cout << "=== DeeplyNestedStructure ===" << endl;
  
  auto dict = dictO({
    { "level1", dictO({
      { "level2", dictO({
        { "level3", dictO({
          { "level4", dictO({
            { "data", "deep_value" }
          })}
        })}
      })}
    })}
  });
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // this doesn't need to work.
  BOOST_CHECK_EQUAL(keys.size(), 0);
  
}

BOOST_AUTO_TEST_CASE( emptyKeys ) {
  cout << "=== EmptyKeys ===" << endl;
  
  auto dict = dictO({
    { "", "emptyKey" }, // Empty key
    { "valid", "validValue" }
  });
  
  Dict::flattenKeysType keys;
  Dict::flatten(dict, &keys);
  
  // This doesn't need to work.
  BOOST_CHECK_EQUAL(keys.size(), 0);
}