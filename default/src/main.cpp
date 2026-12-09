#include <Geode/Geode.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <Geode/modify/CCSprite.hpp>

using namespace geode::prelude;

// Bỏ lớp phủ màu xanh ở sảnh chính (Main Menu)
class $modify(NoBlueMenuGameLayer, MenuGameLayer) {
    void update(float dt) {
        MenuGameLayer::update(dt);
        if (this->m_backgroundSprite) {
            this->m_backgroundSprite->setColor({255, 255, 255});
        }
    }
};

// Bỏ lớp phủ màu xanh ở các menu phụ
class $modify(NoBlueGradientBG, CCSprite) {
    static CCSprite* create(const char* pszFileName) {
        auto sprite = CCSprite::create(pszFileName);
        if (sprite && pszFileName && std::string(pszFileName) == "GJ_gradientBG.png") {
            sprite->setTag(999111);
        }
        return sprite;
    }

    void setColor(const ccColor3B& color3) {
        if (this->getTag() == 999111) {
            CCSprite::setColor({255, 255, 255});
            return;
        }
        CCSprite::setColor(color3);
    }
};
