/*
  dict.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 7-Nov-2025
    
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/dict
*/

#include "dict.hpp"
#include "stringutils.hpp"
#include "log.hpp"

#include <rfl.hpp>
#include <rfl/json.hpp>
#ifdef USE_YAML
#include <rfl/yaml.hpp>
#endif
#include <boost/log/trivial.hpp>

using namespace vops;
namespace fs = std::filesystem;

std::optional<std::string> Dict::getString(std::optional<DictO> obj, const std::string &name) {

  if (!obj) {
    return std::nullopt;
  }
  
  auto prop = obj->get(name);
  if (!prop) {
    return std::nullopt;
  }
  
  return getString(*prop);
  
}

std::optional<std::string> Dict::getStringG(std::optional<DictG> g, const std::string &name) {

  if (!g) {
    return std::nullopt;
  }
  auto obj = getObject(*g);
  if (!obj) {
    return std::nullopt;
  }
  
  return getString(*obj, name);
  
}

std::optional<int64_t> Dict::getNum(std::optional<DictO> obj, const std::string &name) {

  if (!obj) {
    return std::nullopt;
  }
  
  auto prop = obj->get(name);
  if (!prop) {
    return std::nullopt;
  }
  
  return getNum(*prop);
  
}

std::optional<int64_t> Dict::getNumG(std::optional<DictG> g, const std::string &name) {

  if (!g) {
    return std::nullopt;
  }
  
  auto obj = getObject(*g);
  if (!obj) {
    return std::nullopt;
  }
  
  return getNum(*obj, name);
  
}

std::optional<double> Dict::getDouble(std::optional<DictO> obj, const std::string &name) {

  if (!obj) {
    return std::nullopt;
  }
  
  auto prop = obj->get(name);
  if (!prop) {
    return std::nullopt;
  }
  
  return getDouble(*prop);
  
}

std::optional<double> Dict::getDoubleG(std::optional<DictG> g, const std::string &name) {

  if (!g) {
    return std::nullopt;
  }
  
  auto obj = getObject(*g);
  if (!obj) {
    return std::nullopt;
  }
  
  return getDouble(*obj, name);
  
}

std::optional<bool> Dict::getBool(std::optional<DictO> obj, const std::string &name) {

  if (!obj) {
    return std::nullopt;
  }
  
  auto prop = obj->get(name);
  if (!prop) {
    return std::nullopt;
  }
  
  return getBool(*prop);
  
}

std::optional<bool> Dict::getBoolG(std::optional<DictG> g, const std::string &name) {

  if (!g) {
    return std::nullopt;
  }
  auto obj = getObject(*g);
  if (!obj) {
    return std::nullopt;
  }
  
  return getBool(*obj, name);
  
}

std::optional<DictO> Dict::getObject(std::optional<DictO> obj, const std::string &name) {

  if (!obj) {
    return std::nullopt;
  }
  
  auto prop = obj->get(name);
  if (!prop) {
    return std::nullopt;
  }
  
  return getObject(*prop);
  
}

std::optional<DictO> Dict::getObjectG(std::optional<DictG> g, const std::string &name) {

  if (!g) {
    return std::nullopt;
  }
  auto obj = getObject(*g);
  if (!obj) {
    return std::nullopt;
  }
  
  return getObject(*obj, name);
  
}

std::optional<DictG> Dict::getGeneric(std::optional<DictO> obj, const std::string &name) {

  if (!obj) {
    return std::nullopt;
  }
  
  auto prop = obj->get(name);
  if (!prop) {
    return std::nullopt;
  }
  
  return *prop;
  
}

std::optional<DictG> Dict::getGenericG(std::optional<DictG> g, const std::string &name) {

  if (!g) {
    return std::nullopt;
  }
  auto obj = getObject(*g);
  if (!obj) {
    return std::nullopt;
  }
  
  return getGeneric(*obj, name);
  
}

std::optional<DictV> Dict::getVector(std::optional<DictO> obj, const std::string &name) {

  if (!obj) {
    return std::nullopt;
  }
  
  auto prop = obj->get(name);
  if (!prop) {
    return std::nullopt;
  }
  
  return getVector(*prop);
  
}

std::optional<DictV> Dict::getVectorG(std::optional<DictG> g, const std::string &name) {

  if (!g) {
    return std::nullopt;
  }
  auto obj = getObject(*g);
  if (!obj) {
    return std::nullopt;
  }
  
  return getVector(*obj, name);
  
}

std::optional<DictO> Dict::getObject(const DictG &obj) {

  std::optional<DictO> dict;
  std::visit([&dict](const auto &field) {
  
    if constexpr (std::is_same<std::decay_t<decltype(field)>, DictO>()) {
      dict = field;
    }

  }, obj.variant());

  return dict;
  
}

std::optional<DictO> Dict::getObject(std::optional<DictG> obj) {

  if (!obj) {
    return std::nullopt;
  }
  return getObject(*obj);
  
}

std::optional<DictO> Dict::getObject(rfl::Result<DictG> result) {

  if (!result) {
    return std::nullopt;
  }
  return getObject(*result);
  
}

bool Dict::isVector(const DictG &obj) {

  bool found = false;
  std::visit([&found](const auto &field) {
  
    if constexpr (std::is_same<std::decay_t<decltype(field)>, DictV>()) {
      found = true;
    }

  }, obj.variant());

  return found;
  
}

std::optional<DictV> Dict::getVector(const DictG &obj) {

  std::optional<DictV> v;
  std::visit([&v](const auto &field) {
  
    if constexpr (std::is_same<std::decay_t<decltype(field)>, DictV>()) {
      v = field;
    }

  }, obj.variant());

  return v;
  
}

std::optional<DictV> Dict::getVector(rfl::Result<DictG> result) {

  if (!result) {
    return std::nullopt;
  }
  return getVector(*result);
  
}

std::optional<std::string> Dict::getString(const DictG &obj) {

  std::optional<std::string> str;
  std::visit([&str](const auto &field) {
  
    if constexpr (std::is_same<std::decay_t<decltype(field)>, std::string>()) {
      str = field;
    }

  }, obj.variant());

  return str;
  
}

std::optional<std::string> Dict::getString(rfl::Result<DictG> result) {

  if (!result) {
    return std::nullopt;
  }
  return getString(*result);
  
}

std::optional<int64_t> Dict::getNum(const DictG &obj) {

  std::optional<int64_t> i;
  std::visit([&i](const auto &field) {
  
    if constexpr (std::is_same<std::decay_t<decltype(field)>, int32_t>() || std::is_same<std::decay_t<decltype(field)>, int64_t>()) {
      i = field;
    }

  }, obj.variant());

  return i;
  
}

std::optional<int64_t> Dict::getNum(rfl::Result<DictG> result) {

  if (!result) {
    return std::nullopt;
  }
  return getNum(*result);
  
}

std::optional<double> Dict::getDouble(const DictG &obj) {

  std::optional<double> i;
  std::visit([&i](const auto &field) {
  
    if constexpr (std::is_same<std::decay_t<decltype(field)>, int32_t>() || std::is_same<std::decay_t<decltype(field)>, double>()) {
      i = field;
    }

  }, obj.variant());

  return i;
  
}

std::optional<double> Dict::getDouble(rfl::Result<DictG> result) {

  if (!result) {
    return std::nullopt;
  }
  return getDouble(*result);
  
}

std::optional<bool> Dict::getBool(const DictG &obj) {

  std::optional<bool> b;
  std::visit([&b](const auto &field) {
  
    if constexpr (std::is_same<std::decay_t<decltype(field)>, bool>()) {
      b = field;
    }
  }, obj.variant());

  return b;
  
}

std::optional<bool> Dict::getBool(rfl::Result<DictG> result) {

  if (!result) {
    return std::nullopt;
  }
  return getBool(*result);
  
}

std::string Dict::toString(const DictG &g, bool pretty, const std::string &format) {

  if (format == ".json") {
    if (pretty) {
      return rfl::json::write(g, rfl::json::pretty);
    }
    return rfl::json::write(g);
  }
  
#ifdef USE_YAML
  if (format == ".yml") {
    return rfl::yaml::write(g);
  }
#endif

  BOOST_LOG_TRIVIAL(error) << "invalid format " << format;
  return "???";

}

template<typename T>
std::optional<DictG> Dict::parse(T &s, const std::string &format) {

  if (format == ".json") {
    auto g = rfl::json::read<DictG>(s);
    if (g) {
      return *g;
    }
  }
#ifdef USE_YAML
  else if (format == ".yml") {
    auto g = rfl::yaml::read<DictG>(s);
    if (g) {
      return *g;
    }
  }
#endif
  else {
    BOOST_LOG_TRIVIAL(error) << "invalid format " << format;
    return std::nullopt;
  }
  
  BOOST_LOG_TRIVIAL(error) << "could not parse std::string to " << format;
  return std::nullopt;

}

std::optional<DictG> Dict::parseString(const std::string &s, const std::string &format) {
  return parse(s, format);
}

std::optional<DictG> Dict::parseStream(std::istream &s, const std::string &format) {
  return parse(s, format);
}

DictG resolveJSONIncludes(const fs::path &path, const DictG &g, bool silent) {

  auto obj = vops::Dict::getObject(g);
  if (obj) {
    DictO newobj;
    for (auto i: *obj) {
      auto k = get<0>(i);
//      BOOST_LOG_TRIVIAL(trace) << "processing " << k;
      if (k == "...") {
        auto s = vops::Dict::getString(get<1>(i));
        if (!s) {
          BOOST_LOG_TRIVIAL(error) << "include must be string path";
          continue;
        }
        if ((*s)[0] != '<' || (*s)[s->size()-1] != '>') {
          BOOST_LOG_TRIVIAL(error) << "invalid include filename format. Must have <> around it.";
          continue;
        }
        auto p = path / (s->substr(1, s->size()-2));
        if (!fs::exists(p)) {
          if (!silent) {
            BOOST_LOG_TRIVIAL(error) << "external include missing " << p.string();
          }
          continue;
        }
        auto d = vops::Dict::parseFile(p, silent);
        if (d) {
          auto o = Dict::getObject(*d);
          if (!o) {
            BOOST_LOG_TRIVIAL(error) << "only support including objects";
            continue;
          }
          newobj = *o;
        }
      }
      else {
        newobj[k] = resolveJSONIncludes(path, get<1>(i), silent);
      }
    }
    return newobj;
  }
  else {
    auto v = vops::Dict::getVector(g);
    if (v) {
      DictV v2;
      transform(v->begin(), v->end(), back_inserter(v2), [path, silent](auto e) {
        return resolveJSONIncludes(path, e, silent);
      });
      return v2;
    }
  }
  return g;
}

std::optional<DictG> Dict::parseFile(const std::string &fn, bool silentinclude) {

  fs::path p = fn;

  if (p.extension() == ".json") {
    auto g = rfl::json::load<DictG>(fn);
    if (g) {
      return resolveJSONIncludes(p.parent_path(), *g, silentinclude);
    }
  }
#ifdef USE_YAML
  else if (p.extension() == ".yml") {
    auto g = rfl::yaml::load<DictG>(fn);
    if (g) {
      return *g;
    }
  }
#endif
  else {
    BOOST_LOG_TRIVIAL(error) << "invalid format " << p.extension();
    return std::nullopt;
  }
  
  BOOST_LOG_TRIVIAL(error) << "could not parse " << fn;
  return std::nullopt;
  
}

DictO Dict::removeKey(const DictO &m, const std::string &key) {

  DictO m2;
  
  // TBD: how do we do this with copy_if etc.
  for (auto i: m) {
    auto k = get<0>(i);
    if (k != key) {
      m2[k] = get<1>(i);
    }
  }
  
  return m2;
}

DictO Dict::filterKeys(const DictO &m, const std::vector<std::string> &keys) {

  DictO m2;

  // TBD: how do we do this with copy_if etc.
  for (auto i: m) {
    auto k = get<0>(i);
    if (find(keys.begin(), keys.end(), k) == keys.end()) {
      m2[k] = get<1>(i);
    }
  }
  
  return m2;
  
}

std::optional<std::string> Dict::getFirstKey(const DictO &d) {
  for (auto i: d) {
    return i.first;
  }
  return std::nullopt;
}

std::optional<DictO> Dict::diff(const DictO &obj1, const DictO &obj2) {

  std::optional<DictO> d;
  
  // test values for all keys in obj1.
  for (auto i: obj1) {
    std::optional<DictG> diffval;
    auto s2 = Dict::getString(obj2, get<0>(i));
    if (s2) {
      // value is a string.
      auto s1 = Dict::getString(obj1, get<0>(i));
      if (s1 && *s1 == *s2) {
        continue;
      }
      diffval = *s2;
    }
    else {
      auto n2 = Dict::getNum(obj2, get<0>(i));
      if (n2) {
        auto n1 = Dict::getNum(obj1, get<0>(i));
        if (n1 && *n1 == *n2) {
          continue;
        }
        diffval = *n2;
      }
      else {
        auto b2 = Dict::getBool(obj2, get<0>(i));
        if (b2) {
          auto b1 = Dict::getBool(obj1, get<0>(i));
          if (b1 && *b1 == *b2) {
              continue;
          }
          diffval = *b2;
        }
        else {
          auto d2 = Dict::getDouble(obj2, get<0>(i));
          if (d2) {
            auto d1 = Dict::getDouble(obj1, get<0>(i));
            if (d1 && *d1 == *d2) {
              continue;
            }
            diffval = *d2;
          }
          else {
            auto g2 = Dict::getGeneric(obj2, get<0>(i));
            if (!g2) {
              // only in 1.
              diffval = *Dict::getGeneric(obj1, get<0>(i));;
            }
            else {
              BOOST_LOG_TRIVIAL(warning) << "ignoring " << get<0>(i);
            }
          }
        }
      }
    }
    
    // wd found a difference
    if (diffval) {
      if (!d) {
        d = DictO();
      }
      (*d)[get<0>(i)] = *diffval;
    }

  }
  
  // add in all obj2 keys that aren't in obj1.
  for (auto i: obj2) {
    auto s1 = Dict::getGeneric(obj1, get<0>(i));
    if (!s1) {
      if (!d) {
        d = DictO();
      }
      (*d)[get<0>(i)] = get<1>(i);
    }
  }
    
  return d;
}

std::optional<vops::DictG> Dict::getPath(const DictO &obj, const std::string &path) {

  std::vector<std::string> parts;
  StringUtils::splitString(path, '.', &parts);
  auto o = obj;
  for (auto i=0; i<parts.size()-1; i++) {
    auto so = Dict::getObject(o, parts[i]);
    if (!so) {
      BOOST_LOG_TRIVIAL(error) << "path " << path << " not found";
      return std::nullopt;
    }
    o = *so;
  }
  return Dict::getGeneric(o, parts.back());

}

void Dict::addToPath(DictO *obj, const std::string &path, const DictG &value) {

  std::vector<std::string> parts;
  StringUtils::splitString(path, '.', &parts);
  
  if (parts.size() == 0) {
    *obj = DictO();
    return;
  }
  
  auto i = parts.rbegin();
  *obj = dictO({{ *i, value }});
  i++;
  for (; i != parts.rend(); i++) {
    *obj = dictO({{ *i, *obj }});
  }

}

void Dict::flattenVector(const vops::DictV &vec, const std::string &mainkey, vops::Dict::flattenKeysType *keys) {

  if (vec.size() == 0) {
    std::stringstream ss;
    keys->push_back(std::make_pair(mainkey, "[]"));
    return;
  }
  
  for (int i=0; i<vec.size(); i++) {
  
    auto s = Dict::getString(vec[i]);
    if (s) {
      std::stringstream ss;
      ss << mainkey << "[" << i << "]";
      keys->push_back(std::make_pair(ss.str(), *s));
      continue;
    }
    auto o = Dict::getObject(vec[i]);
    if (o) {
      for (auto [k, v]: *o) {
        std::stringstream ss;
        ss << mainkey << "[" << i << "]" << k;
        std::string key = ss.str();
        auto s = Dict::getString(v);
        if (s) {
          keys->push_back(std::make_pair(key, *s));
          continue;
        }
        auto vec = Dict::getVector(v);
        if (vec) {
          flattenVector(*vec, key, keys);
          continue;
        }
        BOOST_LOG_TRIVIAL(warning) << "only vectors or strings support for flatten in " << mainkey << " " << k;
      }
      continue;
    }
    BOOST_LOG_TRIVIAL(warning) << "only vectors of objects are supported in flatten for " << mainkey << " index " << i;
  }

}

// this was developed by Qwen 3 and fixed by me.
// the original implementation had an if/then/else pyramid of doom and
// this entire function was declared as a lambda inside Dict::flatten

void Dict::flattenNested(const vops::DictO &nestedObj, const std::string &prefix, vops::Dict::flattenKeysType *keys) {

  for (auto [k, v]: nestedObj) {
  
    std::string fullkey = prefix.empty() ? k : prefix + "." + k;
    
    auto vec = getVector(v);
    if (vec) {
      flattenVector(*vec, fullkey, keys);
      continue;
    } 

    auto s = getString(v);
    if (s) {
      keys->push_back(make_pair(fullkey, *s));
      continue;
    } 

    auto i = getNum(v);
    if (i) {
      keys->push_back(make_pair(fullkey, std::to_string(*i)));
      continue;
    } 

    auto b = getBool(v);
    if (b) {
      keys->push_back(make_pair(fullkey, *b ? "true" : "false"));
      continue;
    } 

    auto d = getDouble(v);
    if (d) {
      keys->push_back(make_pair(fullkey, std::to_string(*d)));
      continue;
    } 

    auto o = getObject(v);
    if (o) {
      // recurseivly flatten. Qwen had coded this as a lambda but it
      // is simpler as a static function.
      flattenNested(*o, fullkey, keys);
      continue;
    } 

    BOOST_LOG_TRIVIAL(warning) << "skipping key in flattenNested " << fullkey;
  }
   
}

void Dict::flatten(const vops::DictO &obj, vops::Dict::flattenKeysType *keys) {

  for (auto [k, v]: obj) {
    
    auto vec = getVector(v);
    if (vec) {
      flattenVector(*vec, k, keys);
      continue;
    }
    auto s = getString(v);
    if (s) {
      keys->push_back(make_pair(k,*s));
      continue;
    }
    auto i = getNum(v);
    if (i) {
      // always string keys!
      keys->push_back(make_pair(k, std::to_string(*i)));
      continue;
    }
    auto b = getBool(v);
    if (b) {
      // always string keys!
      keys->push_back(make_pair(k, *b ? "true" : "false"));
      continue;
    }
    auto d = getDouble(v);
    if (d) {
      // always string keys!
      keys->push_back(make_pair(k, std::to_string(*d)));
      continue;
    }
    auto o = getObject(v);
    if (o) {
      flattenNested(*o, k, keys);
      continue;
    }
    
    BOOST_LOG_TRIVIAL(warning) << "only vectors of objects in are supported in flatten for " << k;

  }
    
}

void Dict::unFlatten(const vops::Dict::flattenKeysType &keys, vops::DictO *obj) {

  // keys look like either:
  //   mainkey[i]key        -> obj[mainkey][i][key] = value
  //   mainkey[i]key[j]     -> obj[mainkey][i][key][j] = value
  // which is exactly what flatten produces.
  // this function was mainly Claude and and Opus 5.5's work
  // with some slight reformatting.
  
  struct UnFlattenObj {
    std::vector<std::string> order;
    std::map<std::string, std::string> strings;
    std::map<std::string, std::vector<std::optional<std::string> > > vectors;
  };

  std::vector<std::string> mainorder;
  std::map<std::string, std::vector<UnFlattenObj> > mains;

  for (auto [key, value]: keys) {
  
    size_t pos = key.find('[');
    if (pos == std::string::npos || pos == 0) {
      BOOST_LOG_TRIVIAL(warning) << "no main key and index in unFlatten for " << key;
      continue;
    }
    std::string mainkey = key.substr(0, pos);
    auto i = parseIndex(key, &pos);
    if (!i) {
      BOOST_LOG_TRIVIAL(warning) << "invalid index in unFlatten for " << key;
      continue;
    }
    size_t end = key.find('[', pos);
    std::string name = key.substr(pos, end == std::string::npos ? std::string::npos : end - pos);
    if (name.empty()) {
      BOOST_LOG_TRIVIAL(warning) << "missing key name in unFlatten for " << key;
      continue;
    }
    std::optional<size_t> j;
    if (end != std::string::npos) {
      pos = end;
      j = parseIndex(key, &pos);
      if (!j || pos != key.size()) {
        BOOST_LOG_TRIVIAL(warning) << "invalid nested index in unFlatten for " << key;
        continue;
      }
    }

    if (mains.find(mainkey) == mains.end()) {
      mainorder.push_back(mainkey);
    }
    auto &vec = mains[mainkey];
    if (vec.size() <= *i) {
      vec.resize(*i + 1);
    }
    auto &o = vec[*i];

    if (j) {
      if (o.strings.find(name) != o.strings.end()) {
        BOOST_LOG_TRIVIAL(warning) << "key is both a string and a vector in unFlatten for " << key;
        continue;
      }
      if (o.vectors.find(name) == o.vectors.end()) {
        o.order.push_back(name);
      }
      auto &v = o.vectors[name];
      if (v.size() <= *j) {
        v.resize(*j + 1);
      }
      v[*j] = value;
      continue;
    }

    if (o.vectors.find(name) != o.vectors.end()) {
      BOOST_LOG_TRIVIAL(warning) << "key is both a vector and a string in unFlatten for " << key;
      continue;
    }
    if (o.strings.find(name) == o.strings.end()) {
      o.order.push_back(name);
    }
    o.strings[name] = value;
  }

  for (auto mainkey: mainorder) {
    DictV vec;
    for (auto &o: mains[mainkey]) {
      DictO newobj;
      for (auto name: o.order) {
        auto s = o.strings.find(name);
        if (s != o.strings.end()) {
          if (s->second == "[]") {
            newobj[name] = DictV();
          }
          else {
            newobj[name] = s->second;
          }
          continue;
        }
        DictV v;
        for (auto e: o.vectors[name]) {
          // Missing indexes become empty strings
          v.push_back(e ? *e : "");
        }
        newobj[name] = v;
      }
      vec.push_back(newobj);
    }
    (*obj)[mainkey] = vec;
  }
  
}

std::optional<size_t> Dict::parseIndex(const std::string &s, size_t *pos) {

  if (*pos >= s.size() || s[*pos] != '[') {
    return std::nullopt;
  }
  size_t close = s.find(']', *pos);
  if (close == std::string::npos || close == *pos + 1) {
    return std::nullopt;
  }
  std::string num = s.substr(*pos + 1, close - *pos - 1);
  if (num.find_first_not_of("0123456789") != std::string::npos) {
    return std::nullopt;
  }
  *pos = close + 1;
  return std::stoul(num);
  
}

