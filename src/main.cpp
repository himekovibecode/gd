#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <set>

using namespace geode::prelude;

enum class Style { Outline, Modern, Tech, Checker };

// 211: квадрат-заливка, из него строится весь декор
static void piece(LevelEditorLayer* lel, CCPoint pos, float sx, float sy, int color, int order, float rot = 0.f) {
    auto obj = lel->createObject(211, pos, false);
    if (!obj) return;
    obj->updateCustomScaleX(sx);
    obj->updateCustomScaleY(sy);
    obj->setRotation(rot);
    if (obj->m_baseColor) obj->m_baseColor->m_colorID = color;
    obj->m_zOrder = order;
    obj->m_isNoTouch = true;
}

static std::pair<int, int> cell(CCPoint p) {
    return { static_cast<int>(std::round(p.x / 30.f * 2)), static_cast<int>(std::round(p.y / 30.f * 2)) };
}

static void decorate(EditorUI* ui, Style style) {
    std::vector<CCPoint> blocks;
    std::set<std::pair<int, int>> taken;
    for (auto obj : CCArrayExt<GameObject*>(ui->getSelectedObjects())) {
        if (obj->m_objectType != GameObjectType::Solid) continue;
        blocks.push_back(obj->getPosition());
        taken.insert(cell(obj->getPosition()));
    }
    if (blocks.empty()) {
        FLAlertLayer::create("Auto Deco", "Сначала выдели блоки.", "OK")->show();
        return;
    }
    auto lel = ui->m_editorLayer;
    for (auto p : blocks) {
        // заливка
        piece(lel, p, 1.f, 1.f, 1, 1);
        if (style == Style::Modern) piece(lel, p, .6f, .6f, 2, 2);
        if (style == Style::Tech) {
            piece(lel, p, .7f, .08f, 2, 2, 45.f);
            piece(lel, p, .2f, .2f, 3, 3, 45.f);
        }
        if (style == Style::Checker) {
            piece(lel, p + ccp(-7.5f, 7.5f), .5f, .5f, 2, 2);
            piece(lel, p + ccp(7.5f, -7.5f), .5f, .5f, 2, 2);
        }
        // обводка только по внешним краям
        for (auto d : { ccp(0, 1), ccp(0, -1), ccp(1, 0), ccp(-1, 0) }) {
            if (taken.contains(cell(p + d * 30.f))) continue;
            bool horizontal = d.y != 0;
            piece(lel, p + d * 14.25f, horizontal ? 1.f : .05f, horizontal ? .05f : 1.f, 3, 4);
        }
    }
}

class DecoPopup : public Popup {
    EditorUI* m_ui = nullptr;

    bool init(EditorUI* ui) {
        if (!Popup::init(260.f, 220.f)) return false;
        m_ui = ui;
        this->setTitle("Auto Deco");
        std::pair<char const*, Style> const styles[] = {
            { "Outline", Style::Outline }, { "Modern", Style::Modern },
            { "Tech", Style::Tech }, { "Checker", Style::Checker },
        };
        float y = 160.f;
        for (auto [name, style] : styles) {
            auto btn = CCMenuItemExt::createSpriteExtra(ButtonSprite::create(name), [this, style](auto) {
                decorate(m_ui, style);
                this->onClose(nullptr);
            });
            btn->setPosition({ 130.f, y });
            m_buttonMenu->addChild(btn);
            y -= 40.f;
        }
        return true;
    }

public:
    static DecoPopup* create(EditorUI* ui) {
        auto ret = new DecoPopup();
        if (ret->init(ui)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(DecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;
        auto sprite = ButtonSprite::create("Deco");
        sprite->setScale(.6f);
        auto btn = CCMenuItemExt::createSpriteExtra(sprite, [this](auto) {
            DecoPopup::create(this)->show();
        });
        auto menu = CCMenu::create();
        auto size = CCDirector::get()->getWinSize();
        menu->setPosition({ size.width - 100.f, size.height - 60.f });
        menu->addChild(btn);
        this->addChild(menu, 100);
        return true;
    }
};
