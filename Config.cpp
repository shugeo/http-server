//
// Created by george on 20.07.26.
//
#include <yaml-cpp/yaml.h>
#include <iostream>
#include <string>
#include <vector>
#include <optional>
#include <stdexcept>
#include <thread>

#include "Config.h"

namespace config {
    Config* Config::instance = nullptr;

    /* Constructor for config:
     * Config file is a yaml config file with two nodes: general and servers. Servers node contains array of servers.
     * Any server has ip and port. Also, for SSL case (https server) proper SSL certificate should be provided.
     */
    Config::Config(std::string const& fileName)
        : mConfigFilePath(fileName)
    {
        YAML::Node root = YAML::LoadFile(fileName); // кине YAML::BadFile, якщо файл не знайдено

        mGeneralConfig = root["general"].as<GeneralConfig>();

        if (root["servers"]) {
            mServerConfigs = root["servers"].as<std::vector<ServerNode>>();
        }
    }

/* getter for instance */
    Config* Config::get() {
        return Config::instance;
    }

/* call for constructor for config and load config as result */
    void Config::initialize(std::string const& fileName) {
        try {
            Config::instance = new Config(fileName);
        }
        catch (const YAML::BadFile& e) {
            std::cerr << "Cannot get config from file " << e.what() << "\n";
            Config::instance = nullptr;
        }
        catch (const YAML::Exception& e) {
            std::cerr << "Config file error: " << e.what() << "\n";
            Config::instance = nullptr;
        }
    }

    void Config::finalize() {
        delete Config::instance;
    }

    ServerNode& Config::server(size_t id) {
        if (id > (serverCount() - 1)) throw std::out_of_range("Cannot access server with id " + std::to_string(id));
        return mServerConfigs[id];
    }

    GeneralConfig& Config::general() {
        return mGeneralConfig;
    }
}

// YAML lib specific - parsing yaml
namespace YAML {
    template <>
    struct convert<config::ServerNode> {
        static bool decode(const Node& node, config::ServerNode& rhs) {
            if (!node.IsMap()) return false;
            rhs.documentRoot = node["root"].as<std::string>();
            rhs.ip = node["ip"].as<std::string>();
            rhs.port = node["port"].as<unsigned short>();
            if (node["ssl"]) {
                std::vector<std::string> ssl;
                ssl = node["ssl"].as<std::vector<std::string>>();

                if (ssl.empty()) {
                    // this is wrong
                    std::cerr << "Error with ssl config: array of string expected." << std::endl;
                    return false;
                }
                if (ssl.size() == 2) {
                    // the case when we have certificate and key filenames
                    rhs.sslCert = ssl[0]; // TODO: maybe use Config::kSSLCertificate = 0 and Config::kSSLKey = 1
                    rhs.sslKey  = ssl[1]; //       to improve this
                }
                else if (ssl.size() == 3) {
                    rhs.sslCert = ssl[0];
                    rhs.sslKey  = ssl[1];
                    rhs.sslPassword = ssl[2];
                }
                else {
                    std::cerr << "Error with ssl config: expected array of strings with 2 or 3 components. But " << ssl.size() << " given." << std::endl;
                    return false;
                }
            }
            return true;
        }
    };

    template <>
    struct convert<config::GeneralConfig> {
        static bool decode(const Node& node, config::GeneralConfig& rhs) {
            if (!node.IsMap()) return false;
            rhs.name = node["name"].as<std::string>();
            rhs.debug = node["debug"].as<bool>(false); // значення за замовчуванням
            auto coreNumber = std::thread::hardware_concurrency();

            if (node["capacity"]) {
                std::string capacityStr = node["capacity"].as<std::string>();
                if (!capacityStr.empty() && capacityStr.length() < 4) {
                    if (capacityStr.rfind('%') == (capacityStr.length() - 1))
                        rhs.capacity = coreNumber * std::stoi(capacityStr) / 100;
                    else {
                        auto capacity = std::stoi(capacityStr);
                        if (capacity > 0 && capacity < coreNumber - 1)
                            rhs.capacity = capacity;
                        else
                            rhs.capacity = coreNumber / 2;
                    }
                }
            }
            else {
                rhs.capacity = 80 * coreNumber / 100;
            }

            return true;
        }
    };
} // namespace YAML

