#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <array>
#include <cmath>
#include <set>
#include <utility>
#include <vector>

using namespace geode::prelude;

enum class Style {
    Outline, DoubleFrame, Neon, Tech, Checker, Hazard,
    Dots, Stripes, Cross, Diamond, Circuit, Grid,
    Bricks, Pixel, Target, Arrows, Waves, Industrial,
    Cyber, Minimal, Split, Mosaic, Solar, Royal
};

struct StyleInfo {
    char const* name;
    Style style;
};

static constexpr std::array<StyleInfo, 24> STYLES {{
    {"Outline", Style::Outline}, {"Double Frame", Style::DoubleFrame}, {"Neon", Style::Neon},
    {"Tech", Style::Tech}, {"Checker", Style::Checker}, {"Hazard", Style::Hazard},
    {"Dots", Style::Dots}, {"Stripes", Style::Stripes}, {"Cross", Style::Cross},
    {"Diamond", Style::Diamond}, {"Circuit", Style::Circuit}, {"Grid", Style::Grid},
    {"Bricks", Style::Bricks}, {"Pixel", Style::Pixel}, {"Target", Style::Target},
    {"Arrows", Style::Arrows}, {"Waves", Style::Waves}, {"Industrial", Style::Industrial},
    {"Cyber", Style::Cyber}, {"Minimal", Style::Minimal}, {"Split", Style::Split},
    {"Mosaic", Style::Mosaic}, {"Solar", Style::Solar}, {"Royal", Style::Royal}
}};

// Object 211 is the square decoration primitive used by this mod.
static void piece(LevelEditorLayer* lel, CCPoint pos, float sx, float sy,
                  int color, int order, float rot = 0.f) {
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
    return {
        static_cast<int>(std::round(p.x / 15.f)),
        static_cast<int>(std::round(p.y / 15.f))
    };
}

static void bar(LevelEditorLayer* lel, CCPoint p, float length, float thickness,
                int color = 2, float angle = 0.f, int order = 3) {
    piece(lel, p, length, thickness, color, order, angle);
}

static void dots(LevelEditorLayer* lel, CCPoint p, float offset, float size, int color = 2) {
    for (auto d : {ccp(-offset, -offset), ccp(-offset, offset),
                   ccp(offset, -offset), ccp(offset, offset)}) {
        piece(lel, p + d, size, size, color, 4);
    }
}

static void outline(LevelEditorLayer* lel, CCPoint p,
                    std::set<std::pair<int, int>> const& taken,
                    int color = 3, float thickness = .055f, float inset = 14.25f) {
    for (auto d : {ccp(0, 1), ccp(0, -1), ccp(1, 0), ccp(-1, 0)}) {
        if (taken.contains(cell(p + d * 30.f))) continue;
        bool horizontal = d.y != 0;
        piece(lel, p + d * inset,
              horizontal ? 1.f : thickness,
              horizontal ? thickness : 1.f, color, 5);
    }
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
        FLAlertLayer::create("Auto Deco", "Select some solid blocks first.", "OK")->show();
        return;
    }

    auto lel = ui->m_editorLayer;
    for (auto p : blocks) {
        switch (style) {
            case Style::Outline:
                piece(lel, p, 1.f, 1.f, 1, 1);
                outline(lel, p, taken);
                break;
            case Style::DoubleFrame:
                piece(lel, p, 1.f, 1.f, 1, 1);
                outline(lel, p, taken, 3, .075f, 14.f);
                piece(lel, p, .72f, .72f, 2, 3);
                piece(lel, p, .58f, .58f, 1, 4);
                break;
            case Style::Neon:
                piece(lel, p, 1.f, 1.f, 1, 1);
                piece(lel, p, .78f, .78f, 2, 2);
                piece(lel, p, .58f, .58f, 1, 3);
                dots(lel, p, 10.f, .13f, 3);
                outline(lel, p, taken, 2, .08f);
                break;
            case Style::Tech:
                piece(lel, p, 1.f, 1.f, 1, 1);
                bar(lel, p, .82f, .075f, 2, 45.f);
                bar(lel, p, .82f, .075f, 2, -45.f);
                piece(lel, p, .23f, .23f, 3, 4, 45.f);
                outline(lel, p, taken, 3);
                break;
            case Style::Checker:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (auto d : {ccp(-7.5f, 7.5f), ccp(7.5f, -7.5f)})
                    piece(lel, p + d, .5f, .5f, 2, 3);
                outline(lel, p, taken);
                break;
            case Style::Hazard:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (int i = -1; i <= 1; ++i)
                    bar(lel, p + ccp(i * 9.f, 0), .42f, .10f, 3, -45.f, 4);
                outline(lel, p, taken, 3, .09f);
                break;
            case Style::Dots:
                piece(lel, p, 1.f, 1.f, 1, 1);
                dots(lel, p, 8.f, .22f, 2);
                piece(lel, p, .18f, .18f, 3, 4);
                outline(lel, p, taken, 3, .04f);
                break;
            case Style::Stripes:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (int i = -1; i <= 1; ++i)
                    bar(lel, p + ccp(0, i * 7.f), .78f, .09f, 2, 0.f, 3);
                outline(lel, p, taken);
                break;
            case Style::Cross:
                piece(lel, p, 1.f, 1.f, 1, 1);
                bar(lel, p, .88f, .12f, 2);
                bar(lel, p, .88f, .12f, 2, 90.f);
                piece(lel, p, .28f, .28f, 3, 4);
                outline(lel, p, taken);
                break;
            case Style::Diamond:
                piece(lel, p, 1.f, 1.f, 1, 1);
                piece(lel, p, .72f, .72f, 2, 3, 45.f);
                piece(lel, p, .38f, .38f, 1, 4, 45.f);
                outline(lel, p, taken);
                break;
            case Style::Circuit:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (auto d : {ccp(-1, -1), ccp(1, -1), ccp(-1, 1), ccp(1, 1)}) {
                    bar(lel, p + d * 7.f, .34f, .07f, 2, d.x == d.y ? 0.f : 90.f);
                    piece(lel, p + d * 11.f, .16f, .16f, 3, 4);
                }
                piece(lel, p, .2f, .2f, 2, 4);
                outline(lel, p, taken, 3, .045f);
                break;
            case Style::Grid:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (int x = -1; x <= 1; ++x)
                    for (int y = -1; y <= 1; ++y)
                        piece(lel, p + ccp(x * 7.f, y * 7.f), .12f, .12f, 2, 3);
                outline(lel, p, taken);
                break;
            case Style::Bricks:
                piece(lel, p, 1.f, 1.f, 1, 1);
                bar(lel, p + ccp(0, 5.f), .92f, .055f, 2);
                bar(lel, p + ccp(0, -5.f), .92f, .055f, 2);
                bar(lel, p + ccp(-7.f, 2.5f), .055f, .32f, 2);
                bar(lel, p + ccp(7.f, -2.5f), .055f, .32f, 2);
                outline(lel, p, taken);
                break;
            case Style::Pixel:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (auto d : {ccp(-9.f, -9.f), ccp(-9.f, 9.f), ccp(9.f, -9.f), ccp(9.f, 9.f)})
                    piece(lel, p + d, .28f, .28f, 2, 3);
                piece(lel, p, .25f, .25f, 3, 4);
                outline(lel, p, taken);
                break;
            case Style::Target:
                piece(lel, p, 1.f, 1.f, 1, 1);
                piece(lel, p, .78f, .78f, 3, 2);
                piece(lel, p, .58f, .58f, 1, 3);
                piece(lel, p, .36f, .36f, 2, 4);
                piece(lel, p, .14f, .14f, 1, 5);
                break;
            case Style::Arrows:
                piece(lel, p, 1.f, 1.f, 1, 1);
                bar(lel, p + ccp(-4.f, 0), .48f, .09f, 2, 0.f);
                bar(lel, p + ccp(5.f, 0), .42f, .09f, 2, 0.f);
                bar(lel, p + ccp(9.f, 3.f), .20f, .08f, 3, 45.f);
                bar(lel, p + ccp(9.f, -3.f), .20f, .08f, 3, -45.f);
                outline(lel, p, taken);
                break;
            case Style::Waves:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (int i = -1; i <= 1; ++i) {
                    bar(lel, p + ccp(0, i * 6.f), .7f, .055f, 2, 12.f);
                    bar(lel, p + ccp(0, i * 6.f + 2.f), .7f, .045f, 3, -12.f);
                }
                outline(lel, p, taken, 3, .04f);
                break;
            case Style::Industrial:
                piece(lel, p, 1.f, 1.f, 1, 1);
                dots(lel, p, 10.f, .18f, 3);
                bar(lel, p, .55f, .10f, 2);
                piece(lel, p, .18f, .18f, 3, 4);
                outline(lel, p, taken, 3, .10f);
                break;
            case Style::Cyber:
                piece(lel, p, 1.f, 1.f, 1, 1);
                piece(lel, p, .68f, .68f, 2, 3, 45.f);
                bar(lel, p, .88f, .055f, 3, 0.f, 4);
                bar(lel, p, .88f, .055f, 3, 90.f, 4);
                outline(lel, p, taken, 2, .06f);
                break;
            case Style::Minimal:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (auto d : {ccp(-9.f, -9.f), ccp(-9.f, 9.f), ccp(9.f, -9.f), ccp(9.f, 9.f)})
                    piece(lel, p + d, .22f, .22f, 2, 3);
                outline(lel, p, taken, 3, .035f);
                break;
            case Style::Split:
                piece(lel, p, 1.f, 1.f, 1, 1);
                piece(lel, p + ccp(-7.f, 0), .48f, .82f, 2, 3);
                piece(lel, p + ccp(7.f, 0), .48f, .82f, 3, 3);
                bar(lel, p, .9f, .055f, 1, 90.f, 4);
                outline(lel, p, taken);
                break;
            case Style::Mosaic:
                piece(lel, p, 1.f, 1.f, 1, 1);
                for (auto d : {ccp(-7.f, -7.f), ccp(-7.f, 7.f), ccp(7.f, -7.f), ccp(7.f, 7.f)})
                    piece(lel, p + d, .43f, .43f, (d.x == d.y) ? 2 : 3, 3);
                outline(lel, p, taken);
                break;
            case Style::Solar:
                piece(lel, p, 1.f, 1.f, 1, 1);
                piece(lel, p, .34f, .34f, 3, 4);
                for (int a = 0; a < 4; ++a)
                    bar(lel, p, .92f, .055f, 2, a * 45.f, 3);
                outline(lel, p, taken);
                break;
            case Style::Royal:
                piece(lel, p, 1.f, 1.f, 1, 1);
                piece(lel, p, .72f, .72f, 2, 2, 45.f);
                piece(lel, p, .42f, .42f, 1, 3);
                dots(lel, p, 10.f, .12f, 3);
                outline(lel, p, taken, 3, .075f);
                break;
        }
    }
}

class DecoPopup : public Popup {
    EditorUI* m_ui = nullptr;

    bool init(EditorUI* ui) {
        if (!Popup::init(430.f, 360.f)) return false;
        m_ui = ui;
        this->setTitle("Auto Deco - 24 Styles");

        // Three columns keep all 24 styles visible without requiring extra UI dependencies.
        float const startX = 82.f;
        float const gapX = 133.f;
        float const startY = 285.f;
        float const gapY = 32.f;
        for (size_t i = 0; i < STYLES.size(); ++i) {
            auto const& info = STYLES[i];
            auto column = static_cast<int>(i % 3);
            auto row = static_cast<int>(i / 3);
            auto btn = CCMenuItemExt::createSpriteExtra(ButtonSprite::create(info.name), [this, style = info.style](auto) {
                decorate(m_ui, style);
                this->onClose(nullptr);
            });
            btn->setScale(.58f);
            btn->setPosition({startX + column * gapX, startY - row * gapY});
            m_buttonMenu->addChild(btn);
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
        menu->setPosition({size.width - 100.f, size.height - 60.f});
        menu->addChild(btn);
        this->addChild(menu, 100);
        return true;
    }
};
