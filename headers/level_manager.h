#pragma once

#include <unordered_map>
#include <string>

#include "cjson/cJSON.h"

namespace bliss::core
{
    class Level
    {
    public:
        Level(const std::string& p_LevelConfigPath);
        ~Level() = default;
    };

    class LevelManager
    {
    public:
        LevelManager();
        ~LevelManager() = default;

    private:
        Level* m_CurLevel { nullptr };

    public:
        Level* getLevel(const std::string p_KeyName) const noexcept;
    };
}