/************************************************************************
Syed Mohammed Ibaad Ul Haq

Section 2

 This file contains functions for manipulating INI configuration files.
*************************************************************************/
#include <string>
#include "settings.h"
#include "iniparse.h"

// function to add a new section to the INI_CONFIG
void add_ini_section(INI_CONFIG& config, const std::string& section) {
    if (config.find(section) == config.end()) {
        config[section] = std::map<std::string, std::string>();
    }
}

// function to remove a section from the INI_CONFIG
int remove_ini_section(INI_CONFIG& config, const std::string& section) {
    return config.erase(section);
}

// function to get the value of a key from a section in the INI_CONFIG
std::string get_ini_key(const INI_CONFIG& config, const std::string& section, const std::string& key) {
    auto sec_it = config.find(section);
    if (sec_it != config.end()) {
        auto key_it = sec_it->second.find(key);
        if (key_it != sec_it->second.end()) {
            return key_it->second;
        }
    }
    return "";
}

// function to set the value of a key in a section of the INI_CONFIG
void set_ini_key(INI_CONFIG& config, const std::string& section, const std::string& key, const std::string& value) {
    config[section][key] = value;
}

// function to remove a key from a section in the INI_CONFIG
int remove_ini_key(INI_CONFIG& config, const std::string& section, const std::string& key) {
    auto sec_it = config.find(section);
    if (sec_it != config.end()) {
        return sec_it->second.erase(key);
    }
    return 0;
}

// function to read an INI configuration from an input stream
INI_CONFIG read_ini(std::istream& input, int verbosity) {
    INI_CONFIG config;
    std::string line, section;
    int line_num = 0;

    while (std::getline(input, line)) {
        line_num++;
        auto first_char = line.find_first_not_of(" \t");

        if (first_char == std::string::npos || line[first_char] == ';') {
            continue; 
        } else if (line[first_char] == '[') {
            auto closing = line.find(']', first_char + 1);
            section = line.substr(first_char + 1, closing - first_char - 1);
            if (verbosity >= 1) 
                std::cout << "Found section: " << section << '\n';
            add_ini_section(config, section);
        } else {
            auto equals = line.find('=', first_char);
            if (equals != std::string::npos) {
                std::string key = line.substr(first_char, equals - first_char);
                std::string value = line.substr(equals + 1);
                key.erase(0, key.find_first_not_of(" \t"));
                key.erase(key.find_last_not_of(" \t") + 1);
                value.erase(0, value.find_first_not_of(" \t")); 
                value.erase(value.find_last_not_of(" \t") + 1);
                if (verbosity >= 1) 
                    std::cout << "Found key: " << key << " with value: " << value << '\n';
                if (!section.empty()) {
                    set_ini_key(config, section, key, value);
                }
            }
        }

        if (verbosity >= 2)
            std::cout << line_num << ": " << line << '\n';
    }

    for (auto it = config.begin(); it != config.end(); ) {
        if (it->second.empty()) {
            it = config.erase(it); 
        } else {
            ++it;
        }
    }

    return config;
}

// function to write an INI configuration to an output stream
bool write_ini(std::ostream& ost, const INI_CONFIG& config) {
    for (const auto& section : config) {
        ost << '[' << section.first << "]\n";
        for (const auto& key : section.second) {
            ost << key.first << '=' << key.second << '\n';
        }
        ost << '\n';
    }
}

// function to print an INI configuration to an output stream
void print_ini(std::ostream& ost, const INI_CONFIG& config) {
    if (config.empty()) {
        ost << "Configuration is empty. Nothing to print\n";
    } else {
        for (const auto& section : config) {
            if (section.second.empty()) {
                ost << "Section \"" << section.first << "\" is empty\n";
            } else {
                for (const auto& key : section.second) {
                    ost << section.first << '.' << key.first << "	=\"" << key.second << "\"\n";
                }
            }
        }
        ost << '\n';
    }
}

