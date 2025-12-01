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
template<class F, class T>
class LexicalCast{
public:
    T operator()(const F& val){
        return boost::lexical_cast<T>(val);
    }
};

// 偏特化 vector fromString
template<class T>
class LexicalCast<std::string, std::vector<T>>{
public:
    std::vector<T> operator()(const std::string& yaml_str){
        YAML::Node node = YAML::Load(yaml_str);
        std::vector<T> vec;
        std::stringstream ss;
        for(size_t i = 0; i < node.size(); ++i){
            // node[i] -> str -> type
            ss.str("");
            ss << node[i];
            vec.push_back(LexicalCast<std::string, T>()(ss.str()));
        }
        return vec;
    }
};


// 偏特化 vector toString
template<class F>
class LexicalCast<std::vector<F>, std::string>{
public:
    std::string operator()(const std::vector<F>& values){
        YAML::Node nodes(YAML::NodeType::Sequence);
        for(const F& v : values){
            // F -> string -> Node
            nodes.push_back(YAML::Load(LexicalCast<F, std::string>()(v)));
        }
        std::stringstream ss;
        ss << nodes;
        return ss.str();
    }
};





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