//
// Created by GS <sgazeos@gmail.com> on 20.07.26.
//

#ifndef __HTTP_SERVER_CONFIG__H__
#define __HTTP_SERVER_CONFIG__H__

#include <vector>
#include <string>
namespace config {
    struct ServerNode {
        std::string documentRoot;
        std::string ip;
        unsigned short port;
        std::string sslCert;
        std::string sslKey;
        std::string sslPassword;
    };

    struct GeneralConfig {
        std::string name;
        bool debug{};
        unsigned short capacity;
    };

    class Config {
    public:
        static Config* get();
        static void initialize(std::string const& fileName);
        static void finalize();
        GeneralConfig& general();
        ServerNode& server(size_t index);
        [[nodiscard]] size_t serverCount() const { return mServerConfigs.size(); }

    private:
        Config();
        ~Config() {}
        explicit Config(std::string const& configFile);
        GeneralConfig mGeneralConfig;
        std::vector<ServerNode> mServerConfigs;
        std::string mConfigFilePath;
        static Config* instance;
    };
}

#endif //__HTTP_SERVER_CONFIG__H__
