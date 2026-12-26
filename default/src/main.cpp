#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>

using namespace geode::prelude;

// Hàm xử lý logic tự decor
void runAutoDecor(LevelEditorLayer* editor) {
    if (!editor) return;

    // Tạo danh sách tạm chứa các object mới để tránh lỗi vòng lặp vô tận
    std::vector<GameObject*> blocksToDecorate;

    // 1. Quét toàn bộ object đang có trong level
    for (auto obj : CCArrayExt<GameObject*>(editor->m_objects)) {
        // ID 1 là block vuông cơ bản trong Geometry Dash
        if (obj->m_objectID == 1) {
            blocksToDecorate.push_back(obj);
        }
    }

    // 2. Sinh ra object trang trí tại vị trí các block đã tìm thấy
    for (auto block : blocksToDecorate) {
        CCPoint pos = block->getPosition();

        // ID 1888 là một dạng object Glow cơ bản
        // Hàm createObjectsFromString giúp tạo object nhanh theo chuẩn chuỗi của GD
        std::string objStr = fmt::format("1,1888,2,{},3,{},21,1,24,-1;", pos.x, pos.y);
        editor->createObjectsFromString(objStr.c_str(), true, true);
    }

    // Cập nhật lại giao diện Editor
    editor->updateOptions();
    FLAlertLayer::create("Auto Decor", "Da trang tri xong!", "OK")->show();
}

// 3. Hook vào menu Pause của Editor để thêm nút bấm
class $modify(MyEditorPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorPauseLayer::init(editor)) return false;

        // Tạo nút bấm chữ "Auto Decor"
        auto btnSprite = ButtonSprite::create("Auto Decor", "goldFont.fnt", "GJ_button_01.png", 0.8f);
        auto btn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyEditorPauseLayer::onAutoDecorBtn)
        );

        // Đặt nút vào menu bên phải màn hình Pause
        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({ 100.f, 50.f }); // Tọa độ hiển thị nút
        this->addChild(menu);

        return true;
    }

    void onAutoDecorBtn(CCObject*) {
        runAutoDecor(this->m_editorLayer);
    }
};
