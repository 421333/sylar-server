#pragma once

#include "yaml-cpp/node/node.h"
#include "yaml-cpp/node/parse.h"
#include "yaml-cpp/node/type.h"
#include <cstddef>
#include <exception>
#include <fstream>
#include <ostream>
#include <sstream>
#include <string>
#include <boost/lexical_cast.hpp>
#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <yaml-cpp/yaml.h>

class ConfigBase{
public:
    ConfigBase(const std::string name,const std::string description)
    : m_name(name)
    ,m_description(description){}
private:
    std::string m_name;
    std::string m_description;
    virtual std::string toString() = 0;
    virtual bool fromString(const std::string& yaml_str) = 0;
};

// 仿函数 基础数据类型的转换 支持int，float 
// F from_type, T to_type
template<class F, class T>
class LexicalCast{
public:
    T operator()(const F& val){
        return boost::lexical_cast<T>(val);
    }
};


// #region 偏特化
    // 模板偏特化vector
    template<class T>
    class LexicalCast<std::string, std::vector<T>>{
    public: 
        std::vector<T> operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            std::vector<T> vec;
            std::stringstream ss;
            for(size_t i = 0; i < node.size(); ++i){
                ss.str("");
                ss<<node[i];
                vec.push_back(LexicalCast<std::string, T>()(ss.str()));    
            }
            return vec;
        }
    };

    template<class T>
    class LexicalCast<std::vector<T>,std::string>{
    public: 
        std::string operator()(const std::vector<T>& v){
            YAML::Node node;
            for(auto& i :v){
                node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
            }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };

    // 模板偏特化list
    template<class T>
    class LexicalCast<std::string, std::list<T>>{
    public: 
        std::list<T> operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            std::list<T> vec;
            std::stringstream ss;
            for(size_t i = 0; i < node.size(); ++i){
                ss.str("");
                ss<<node[i];
                vec.push_back(LexicalCast<std::string, T>()(ss.str()));    
            }
            return vec;
        }
    };

    template<class T>
    class LexicalCast<std::list<T>,std::string>{
    public: 
        std::string operator()(const std::list<T>& v){
            YAML::Node node;
            for(auto& i :v){
                node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
            }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };


    // 模板偏特化set
    template<class T>
    class LexicalCast<std::string, std::set<T>>{
    public: 
        std::set<T> operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            std::set<T> vec;
            std::stringstream ss;
            for(size_t i = 0; i < node.size(); ++i){
                ss.str("");
                ss<<node[i];
                vec.insert(LexicalCast<std::string, T>()(ss.str()));    
            }
            return vec;
        }
    };

    template<class T>
    class LexicalCast<std::set<T>,std::string>{
    public: 
        std::string operator()(const std::set<T>& v){
            YAML::Node node;
            for(auto& i :v){
                node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
            }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };

    // 模板偏特化unordered_set
    template<class T>
    class LexicalCast<std::string, std::unordered_set<T>>{
    public: 
        std::unordered_set<T> operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            std::unordered_set<T> vec;
            std::stringstream ss;
            for(size_t i = 0; i < node.size(); ++i){
                ss.str("");
                ss<<node[i];
                vec.insert(LexicalCast<std::string, T>()(ss.str()));    
            }
            return vec;
        }
    };

    template<class T>
    class LexicalCast<std::unordered_set<T>,std::string>{
    public: 
        std::string operator()(const std::unordered_set<T>& v){
            YAML::Node node;
            for(auto& i :v){
                node.push_back(YAML::Load(LexicalCast<T, std::string>()(i)));
            }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };

    // 模板偏特化map
    template<class T>
    class LexicalCast<std::string, std::map<std::string, T>>{
    public: 
        std::map<std::string, T> operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            std::map<std::string, T> vec;
            std::stringstream ss;
            for(auto it = node.begin(); it != node.end(); ++it){
                ss.str("");
                ss<<it->second;
                vec.insert(std::make_pair(it->first.as<std::string>(), LexicalCast<std::string, T>()(ss.str())));    
            }
            return vec;
        }
    };

    template<class T>
    class LexicalCast<std::map<std::string, T>,std::string>{
    public: 
        std::string operator()(const std::map<std::string, T>& v){
            YAML::Node node;
            for(auto& i :v){
                node[i.first] = YAML::Load(LexicalCast<T, std::string>()(i.second));
            }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };

    // 模板偏特化unordered_map
    template<class T>
    class LexicalCast<std::string, std::unordered_map<std::string, T>>{
    public: 
        std::unordered_map<std::string, T> operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            std::unordered_map<std::string, T> vec;
            std::stringstream ss;
            for(auto it = node.begin(); it != node.end(); ++it){
                ss.str("");
                ss<<it->second;
                vec.insert(std::make_pair(it->first.as<std::string>(), LexicalCast<std::string, T>()(ss.str())));    
            }
            return vec;
        }
    };

    template<class T>
    class LexicalCast<std::unordered_map<std::string, T>,std::string>{
    public: 
        std::string operator()(const std::unordered_map<std::string, T>& v){
            YAML::Node node;
            for(auto& i :v){
                node[i.first] = YAML::Load(LexicalCast<T, std::string>()(i.second));
            }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };
// #endregion



template<class T,class FromStr = LexicalCast<std::string, T>, class ToStr = LexicalCast<T, std::string>>
class ConfigVar : public ConfigBase{
public:
    friend std::ostream& operator<<(std::ostream& os, const ConfigVar<T, FromStr, ToStr>& cfg);
public:
    ConfigVar(const std::string name,const T& value, std::string description = "")
        : ConfigBase(name,description)
        , m_value(value){}
    std::string toString() override{
        try {
            return ToStr()(m_value);
        } catch (const std::exception& e) {
            std::cout << "ConfigVar::toString exeception, convert from " 
                      << typeid(m_value).name() << " to string error." << std::endl;
        }
        return "";
    }

    bool fromString(const std::string& yaml_str) override{
        try {
            setValue(FromStr()(yaml_str));
            return true;
        } catch (const std::exception& e) {
            std::cout << "ConfigVar::fromString exeception, convert from string to " 
                      << typeid(m_value).name() <<  " error." << std::endl;
        }
        return false;
    }

    const T& getValue() const {
        return m_value;
    }

    void setValue(const T& value) {
        m_value = value;
    }

private:
    T m_value;
};


// 放在某个公共头（如 config.h 之后、或 tests/test_config.cc 顶部）
template<class T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec) {
    os << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        os << vec[i];
        if (i + 1 != vec.size()) os << ", ";
    }
    os << "]";
    return os;
}