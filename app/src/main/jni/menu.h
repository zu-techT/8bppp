#pragma once

#include <Vector/Vectors.h>
#include <imgui/imgui.h>
#include "include/font_arial_black.h"
#include "include/font_segoeui.h"
#include "include/font_fontawesome.h"

#include "icons/icons.h"

using namespace ImGui;
using namespace std;

#include <chrono>
#include <thread>
#include <vector>
#include <map>
#include <cmath>
#include "include/includes.h"

#include "game.h"
#include "game/Ruleset.h"
#include "imgui/inc/8bp.h"
#include "mod/keylogin.h"
#include "oxorany/oxorany.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <sys/system_properties.h>
#include <ctime>

#define CLAMP(v, min, max) ((v) < (min) ? (min) : ((v) > (max) ? (max) : (v)))

struct MenuState {
    bool isOpen = false;
    int currentTab = 0;
    float sidebarWidth = 210.0f;
    float animProgress = 0.0f;
    float menuAlpha = 0.0f;
    float menuScale = 1.0f;
    float panelWidth = 860.0f;
    float panelHeight = 580.0f;
    bool panelSizeInitialized = false;
    bool resizing = false;
    float navCapsuleY = 0.0f;
    float navCapsuleH = 58.0f;
    float menuOpacity = 0.90f;
    bool showPanelSettings = false;
    ImVec4 accentColor = ImVec4(0.68f, 0.36f, 1.0f, 1.0f);
};
static MenuState g_menu;

static ImFont* g_ArialBlackFont = nullptr;
static ImFont* g_SegoeUIFont = nullptr;
static ImFont* g_IconFont = nullptr;

namespace Theme {
    static const ImU32 BgDeep       = IM_COL32(11, 8, 22, 255);
    static const ImU32 BgPanel      = IM_COL32(20, 14, 38, 235);
    static const ImU32 BgGlass      = IM_COL32(138, 78, 255, 26);
    static const ImU32 BgGlassHover = IM_COL32(175, 118, 255, 48);
    static const ImU32 BlueAccent   = IM_COL32(152, 82, 255, 255);
    static const ImU32 Emerald      = IM_COL32(52, 218, 172, 255);
    static const ImU32 CyanAccent   = IM_COL32(248, 198, 92, 255);
    static const ImU32 Gold         = IM_COL32(255, 196, 74, 255);
    static const ImU32 CyanGlow     = IM_COL32(175, 110, 255, 75);
    static const ImU32 BorderGlass  = IM_COL32(185, 130, 255, 68);
    static const ImU32 BorderTop    = IM_COL32(255, 226, 155, 105);
    static const ImU32 TextPrimary  = IM_COL32(252, 250, 255, 255);
    static const ImU32 TextMuted    = IM_COL32(194, 182, 218, 230);
    static const ImU32 TextDim      = IM_COL32(142, 130, 170, 205);
}

static int64_t G_EXPIRY_TS = 2000000000LL;

static string formatTimestamp(int64_t ts) {
    if (ts <= 0) return O("N/A");
    time_t t = (time_t)ts;
    struct tm tm_info;
    localtime_r(&t, &tm_info);
    char buffer[64];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm_info);
    return string(buffer);
}

static bool DEBUG_BYPASS_LOGIN = false;
static const int CLIENT_VERSION = 1;
static bool g_UpdateRequired = false;
static string g_UpdateURL = "";

static std::string reshapeArabic(const std::string& input) {
    struct CharMapping {
        uint16_t isolated, initial, medial, finalPos;
    };

    static const std::map<uint16_t, CharMapping> map = {
        {0x0621, {0xFE80, 0xFE80, 0xFE80, 0xFE80}},
        {0x0622, {0xFE81, 0xFE81, 0xFE82, 0xFE82}},
        {0x0623, {0xFE83, 0xFE83, 0xFE84, 0xFE84}},
        {0x0624, {0xFE85, 0xFE85, 0xFE86, 0xFE86}},
        {0x0625, {0xFE87, 0xFE87, 0xFE88, 0xFE88}},
        {0x0626, {0xFE89, 0xFE8B, 0xFE8C, 0xFE8A}},
        {0x0627, {0xFE8D, 0xFE8D, 0xFE8E, 0xFE8E}},
        {0x0628, {0xFE8F, 0xFE91, 0xFE92, 0xFE90}},
        {0x0629, {0xFE93, 0xFE93, 0xFE94, 0xFE94}},
        {0x062A, {0xFE95, 0xFE97, 0xFE98, 0xFE96}},
        {0x062B, {0xFE99, 0xFE9B, 0xFE9C, 0xFE9A}},
        {0x062C, {0xFE9D, 0xFE9F, 0xFEA0, 0xFE9E}},
        {0x062D, {0xFEA1, 0xFEA3, 0xFEA4, 0xFEA2}},
        {0x062E, {0xFEA5, 0xFEA7, 0xFEA8, 0xFEA6}},
        {0x062F, {0xFEA9, 0xFEA9, 0xFEAA, 0xFEAA}},
        {0x0630, {0xFEAB, 0xFEAB, 0xFEAC, 0xFEAC}},
        {0x0631, {0xFEAD, 0xFEAD, 0xFEAE, 0xFEAE}},
        {0x0632, {0xFEAF, 0xFEAF, 0xFEB0, 0xFEB0}},
        {0x0633, {0xFEB1, 0xFEB3, 0xFEB4, 0xFEB2}},
        {0x0634, {0xFEB5, 0xFEB7, 0xFEB8, 0xFEB6}},
        {0x0635, {0xFEB9, 0xFEBB, 0xFEBC, 0xFEBA}},
        {0x0636, {0xFEBD, 0xFEBF, 0xFEC0, 0xFEBE}},
        {0x0637, {0xFEC1, 0xFEC3, 0xFEC4, 0xFEC2}},
        {0x0638, {0xFEC5, 0xFEC7, 0xFEC8, 0xFEC6}},
        {0x0639, {0xFEC9, 0xFECB, 0xFECC, 0xFECA}},
        {0x063A, {0xFECD, 0xFECF, 0xFED0, 0xFECE}},
        {0x0641, {0xFED1, 0xFED3, 0xFED4, 0xFED2}},
        {0x0642, {0xFED5, 0xFED7, 0xFED8, 0xFED6}},
        {0x0643, {0xFED9, 0xFEDB, 0xFEDC, 0xFEDA}},
        {0x0644, {0xFEDD, 0xFEDF, 0xFEE0, 0xFEDE}},
        {0x0645, {0xFEE1, 0xFEE3, 0xFEE4, 0xFEE2}},
        {0x0646, {0xFEE5, 0xFEE7, 0xFEE8, 0xFEE6}},
        {0x0647, {0xFEE9, 0xFEEB, 0xFEEC, 0xFEEA}},
        {0x0648, {0xFEED, 0xFEED, 0xFEEE, 0xFEEE}},
        {0x0649, {0xFEEF, 0xFEEF, 0xFEF0, 0xFEF0}},
        {0x064A, {0xFEF1, 0xFEF3, 0xFEF4, 0xFEF2}},
        {0x067E, {0xFB56, 0xFB58, 0xFB59, 0xFB57}},
        {0x0686, {0xFB7A, 0xFB7C, 0xFB7D, 0xFB7B}},
        {0x0698, {0xFB8A, 0xFB8A, 0xFB8B, 0xFB8B}},
        {0x06AF, {0xFB92, 0xFB94, 0xFB95, 0xFB93}}
    };

    auto connectsPrev = [](uint16_t ch) {
        if (map.find(ch) == map.end()) return false;
        return true;
    };

    auto connectsNext = [](uint16_t ch) {
        if (map.find(ch) == map.end()) return false;
        if (ch == 0x0621 || ch == 0x0622 || ch == 0x0623 || ch == 0x0624 ||
            ch == 0x0625 || ch == 0x0627 || ch == 0x0629 || ch == 0x062F ||
            ch == 0x0630 || ch == 0x0631 || ch == 0x0632 || ch == 0x0648 ||
            ch == 0x0649 || ch == 0x0698) return false;
        return true;
    };

    std::vector<uint32_t> codePoints;
    size_t len = input.length();
    for (size_t i = 0; i < len; ) {
        unsigned char c = (unsigned char)input[i];
        if (c < 0x80) { codePoints.push_back(c); i += 1; }
        else if ((c & 0xE0) == 0xC0 && i + 1 < len) {
            codePoints.push_back(((c & 0x1F) << 6) | (input[i + 1] & 0x3F));
            i += 2;
        } else if ((c & 0xF0) == 0xE0 && i + 2 < len) {
            codePoints.push_back(((c & 0x0F) << 12) | ((input[i + 1] & 0x3F) << 6) | (input[i + 2] & 0x3F));
            i += 3;
        } else { i += 1; }
    }

    std::vector<uint32_t> shaped;
    int n = (int)codePoints.size();
    for (int i = 0; i < n; i++) {
        uint32_t cp = codePoints[i];
        if (map.count((uint16_t)cp)) {
            bool prev = (i > 0) && connectsNext((uint16_t)codePoints[i - 1]);
            bool next = (i < n - 1) && connectsPrev((uint16_t)codePoints[i + 1]);

            const auto& m = map.at((uint16_t)cp);
            if (prev && next) shaped.push_back(m.medial);
            else if (prev)    shaped.push_back(m.finalPos);
            else if (next)    shaped.push_back(m.initial);
            else              shaped.push_back(m.isolated);
        } else {
            shaped.push_back(cp);
        }
    }

    std::reverse(shaped.begin(), shaped.end());

    std::string result;
    for (uint32_t cp : shaped) {
        if (cp < 0x80) {
            result += (char)cp;
        } else if (cp < 0x800) {
            result += (char)(0xC0 | (cp >> 6));
            result += (char)(0x80 | (cp & 0x3F));
        } else {
            result += (char)(0xE0 | (cp >> 12));
            result += (char)(0x80 | ((cp >> 6) & 0x3F));
            result += (char)(0x80 | (cp & 0x3F));
        }
    }

    return result;
}

static const char* TR(const char* key) {
    int lang = persistent_int[O("iLanguage")];
    if (lang == 0) return key;

    static std::map<std::string, std::string> shapedCache;

    auto getShaped = [](const char* rawArabic) -> const char* {
        std::string raw(rawArabic);
        if (shapedCache.find(raw) == shapedCache.end()) {
            shapedCache[raw] = reshapeArabic(raw);
        }
        return shapedCache[raw].c_str();
    };

    if (strcmp(key, "Language") == 0) return getShaped("اللغة");
    if (strcmp(key, "English") == 0) return "English";
    if (strcmp(key, "Arabic") == 0) return getShaped("عربي");

    if (strcmp(key, "ESP") == 0) return getShaped("الرسم (ESP)");
    if (strcmp(key, "Auto Play") == 0) return getShaped("اللعب التلقائي");
    if (strcmp(key, "Auto Queue") == 0) return getShaped("الدخول التلقائي");
    if (strcmp(key, "Extra") == 0) return getShaped("إضافات");
    if (strcmp(key, "Info") == 0) return getShaped("معلومات");
    if (strcmp(key, "ESP Settings") == 0) return getShaped("إعدادات الرسم");
    if (strcmp(key, "Extra Settings") == 0) return getShaped("إعدادات إضافية");

    if (strcmp(key, "Draw Prediction Lines") == 0) return getShaped("رسم مسار الكرات");
    if (strcmp(key, "Draw Pockets") == 0) return getShaped("رسم الحفر");
    if (strcmp(key, "Show Ball Numbers") == 0) return getShaped("إظهار أرقام الكرات");
    if (strcmp(key, "Bounce Sync") == 0) return getShaped("مزامنة الارتداد");
    if (strcmp(key, "Line Style") == 0) return getShaped("شكل الخطوط");
    if (strcmp(key, "Solid") == 0) return getShaped("متصل");
    if (strcmp(key, "Stripe") == 0) return getShaped("مقطع");
    if (strcmp(key, "Colors") == 0) return getShaped("ملون");
    if (strcmp(key, "Color Mode") == 0) return getShaped("نمط الألوان");
    if (strcmp(key, "Default") == 0) return getShaped("افتراضي");
    if (strcmp(key, "Vivid") == 0) return getShaped("زاهي");
    if (strcmp(key, "Chroma") == 0) return getShaped("سلاسل ملونة");
    if (strcmp(key, "Line Thickness") == 0) return getShaped("سُمك الخطوط");
    if (strcmp(key, "Line Transparency") == 0) return getShaped("شفافية الخطوط");
    if (strcmp(key, "Pocket Size") == 0) return getShaped("حجم الحفر");
    if (strcmp(key, "Ball Predicted Size") == 0) return getShaped("حجم الكرة المتوقعة");
    if (strcmp(key, "Start Point Size") == 0) return getShaped("حجم نقطة البداية");
    if (strcmp(key, "SAVE CHANGES") == 0) return getShaped("حفظ التغييرات");

    if (strcmp(key, "Enable Auto") == 0) return getShaped("تفعيل التلقائي");
    if (strcmp(key, "Auto Mode") == 0) return getShaped("نمط التلقائي");
    if (strcmp(key, "Auto Aim") == 0) return getShaped("توجيه تلقائي");
    if (strcmp(key, "Play Style") == 0) return getShaped("أسلوب اللعب");
    if (strcmp(key, "Human Play") == 0) return getShaped("لاعب بشري");
    if (strcmp(key, "Wild Play") == 0) return getShaped("لاعب وحشي");
    if (strcmp(key, "9-Ball Strategy") == 0) return getShaped("استراتيجية 9 كرات");
    if (strcmp(key, "Best Shot") == 0) return getShaped("أفضل ضربة");
    if (strcmp(key, "Snipe 9") == 0) return getShaped("إسقاط الكرة 9");
    if (strcmp(key, "Auto Call Pocket") == 0) return getShaped("تحديد الحفرة تلقائياً");
    if (strcmp(key, "Cushion Shot (8-Ball)") == 0) return getShaped("ضربات البند (كرة 8)");
    if (strcmp(key, "Show Pocket Target Visual") == 0) return getShaped("إظهار مؤشر الحفرة المستهدفة");
    if (strcmp(key, "Power Bar Side") == 0) return getShaped("موقع شريط القوة");
    if (strcmp(key, "Left Side") == 0) return getShaped("الجانب الأيسر");
    if (strcmp(key, "Right Side") == 0) return getShaped("الجانب الأيمن");

    if (strcmp(key, "Enable Auto Queue") == 0) return getShaped("تفعيل الدخول التلقائي");
    if (strcmp(key, "Mode") == 0) return getShaped("النمط");
    if (strcmp(key, "Last Selected") == 0) return getShaped("آخر طاولة مختارة");
    if (strcmp(key, "Smart") == 0) return getShaped("ذكائي");
    if (strcmp(key, "Fix Table") == 0) return getShaped("طاولة محددة");
    if (strcmp(key, "Bet Percent") == 0) return getShaped("نسبة الرهان");
    if (strcmp(key, "Select Table") == 0) return getShaped("اختر الطاولة");

    if (strcmp(key, "Disable Ads") == 0) return getShaped("تعطيل الإعلانات");
    if (strcmp(key, "Hide Resolution Text") == 0) return getShaped("إخفاء نص الأبعاد");
    if (strcmp(key, "FPS Counter") == 0) return getShaped("عداد الفريمات");
    if (strcmp(key, "Scanner Level") == 0) return getShaped("مستوى المسح");
    if (strcmp(key, "Prediction FPS") == 0) return getShaped("فريمات التوقع");
    if (strcmp(key, "Prediction After Shot") == 0) return getShaped("التوقع بعد الضربة");
    if (strcmp(key, "Disable Flicker") == 0) return getShaped("منع الوميض");

    if (strcmp(key, "Device") == 0) return getShaped("الجهاز");
    if (strcmp(key, "Model") == 0) return getShaped("الموديل");
    if (strcmp(key, "Status") == 0) return getShaped("الحالة");
    if (strcmp(key, "Activated") == 0) return getShaped("مفعل");
    if (strcmp(key, "Activation Code") == 0) return getShaped("كود التفعيل");
    if (strcmp(key, "Firmware") == 0) return getShaped("النظام");
    if (strcmp(key, "Developer") == 0) return getShaped("المطور");
    if (strcmp(key, "Version") == 0) return getShaped("الإصدار");
    if (strcmp(key, "Unknown") == 0) return getShaped("غير معروف");
    if (strcmp(key, "Active") == 0) return getShaped("نشط");

    return key;
}

static void CheckAppUpdate() {
    thread([]() {
        string response = HttpGet(UPDATE_CHECK_URL);
        if (!response.empty()) {
            try {
                auto respJson = json::parse(response);
                bool forceUpdateVal   = respJson.value("force_update", false);
                int  requiredVersion  = respJson.value("required_version", 1);
                g_UpdateURL           = respJson.value("download_url", "");
                g_UpdateRequired = forceUpdateVal && (CLIENT_VERSION < requiredVersion);
            } catch (...) {}
        }
    }).detach();
}

static float EaseOutBack(float x) {
    const float c1 = 1.70158f;
    const float c3 = c1 + 1.0f;
    return 1.0f + c3 * powf(x - 1.0f, 3.0f) + c1 * powf(x - 1.0f, 2.0f);
}

static float EaseOutQuart(float x) {
    return 1.0f - powf(1.0f - x, 4.0f);
}

static void DrawGradientRect(ImDrawList* dl, ImVec2 p1, ImVec2 p2, ImU32 col1, ImU32 col2, bool horizontal = true) {
    if (horizontal) {
        dl->AddRectFilledMultiColor(p1, p2, col1, col2, col2, col1);
    } else {
        dl->AddRectFilledMultiColor(p1, p2, col1, col1, col2, col2);
    }
}

static float AddDashedLine(ImDrawList* dl, ImVec2 p1, ImVec2 p2, ImU32 col, float thickness, float dash_len = 20.0f, float gap_len = 15.0f, float phase_offset = 0.0f) {
    ImVec2 dir = ImVec2(p2.x - p1.x, p2.y - p1.y);
    float dist = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (dist < 1.0f) return phase_offset;
    dir.x /= dist; dir.y /= dist;

    float cycle = dash_len + gap_len;
    float curr = -fmodf(phase_offset, cycle);
    if (curr > 0.0f) curr -= cycle;
    while (curr < dist) {
        float dashStart = curr;
        float dashEnd   = curr + dash_len;
        float drawStart = ImMax(dashStart, 0.0f);
        float drawEnd   = ImMin(dashEnd,   dist);
        if (drawStart < drawEnd) {
            dl->AddLine(
                ImVec2(p1.x + dir.x * drawStart, p1.y + dir.y * drawStart),
                ImVec2(p1.x + dir.x * drawEnd,   p1.y + dir.y * drawEnd),
                col, thickness);
        }
        curr += cycle;
    }
    return fmodf(phase_offset + dist, cycle);
}

static void DrawSectionHeader(const char* title, const char* subtitle = nullptr) {
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems) return;

    float avW = GetContentRegionAvail().x;
    float fH = GetFontSize();
    float h = subtitle ? (fH + 22.0f) : (fH + 14.0f);

    ImVec2 pos = GetCursorScreenPos();
    ImRect bb(pos, ImVec2(pos.x + avW, pos.y + h));
    ItemSize(ImVec2(avW, h + 6.0f), 0.0f);
    if (!ItemAdd(bb, window->GetID(title))) return;

    ImDrawList* dl = window->DrawList;
    float barH = fH * 0.85f;
    float barY = pos.y + (fH - barH) * 0.5f + 2.0f;
    dl->AddRectFilled(ImVec2(pos.x + 2.0f, barY), ImVec2(pos.x + 6.0f, barY + barH), Theme::CyanAccent, 3.0f);
    dl->AddText(ImVec2(pos.x + 14.0f, pos.y + 2.0f), Theme::CyanAccent, title);

    float lineY = pos.y + fH + 7.0f;
    dl->AddRectFilledMultiColor(
        ImVec2(pos.x + 14.0f, lineY),
        ImVec2(pos.x + avW - 6.0f, lineY + 1.5f),
        IM_COL32(248, 198, 92, 160),
        IM_COL32(152, 82, 255, 110),
        IM_COL32(152, 82, 255, 0),
        IM_COL32(248, 198, 92, 0)
    );

    if (subtitle) {
        dl->AddText(ImVec2(pos.x + 14.0f, lineY + 4.0f), Theme::TextDim, subtitle);
    }
}

static void DrawLiquidGlass(ImDrawList* dl, ImVec2 p1, ImVec2 p2, float rounding, float intensity = 1.0f, bool selected = false) {
    float t = ImGui::GetTime();
    float pulse = 0.55f + 0.45f * sinf(t * 2.8f);

    if (selected) {
        dl->AddRectFilled(p1, p2, IM_COL32(48, 18, 96, (int)(125 * intensity)), rounding);
        dl->AddRectFilledMultiColor(
            p1, p2,
            IM_COL32(152, 82, 255, (int)(54 * intensity)),
            IM_COL32(248, 198, 92, (int)(36 * intensity)),
            IM_COL32(118, 52, 220, (int)(44 * intensity)),
            IM_COL32(152, 82, 255, (int)(38 * intensity))
        );

        dl->AddRect(ImVec2(p1.x - 2.0f, p1.y - 2.0f), ImVec2(p2.x + 2.0f, p2.y + 2.0f),
                    IM_COL32(175, 110, 255, (int)((65 + 32 * pulse) * intensity)), rounding + 2.0f, 0, 2.0f);

        float midY = p1.y + (p2.y - p1.y) * 0.45f;
        dl->AddRectFilled(p1, ImVec2(p2.x, midY), IM_COL32(255, 245, 225, (int)(30 * intensity)), rounding);

        dl->AddRect(p1, p2, IM_COL32(248, 198, 92, (int)(225 * intensity)), rounding, 0, 1.7f);
        dl->AddRect(ImVec2(p1.x + 1.2f, p1.y + 1.2f), ImVec2(p2.x - 1.2f, p2.y - 1.2f),
                    IM_COL32(165, 95, 255, (int)(165 * intensity)), rounding - 1.0f, 0, 1.2f);

        float w = p2.x - p1.x;
        float h = p2.y - p1.y;
        float perim = 2.0f * (w + h);
        float phase = fmodf(t * 0.40f, 1.0f) * perim;
        ImVec2 streamPt;
        if (phase < w) {
            streamPt = ImVec2(p1.x + phase, p1.y);
        } else if (phase < w + h) {
            streamPt = ImVec2(p2.x, p1.y + (phase - w));
        } else if (phase < 2.0f * w + h) {
            streamPt = ImVec2(p2.x - (phase - w - h), p2.y);
        } else {
            streamPt = ImVec2(p1.x, p2.y - (phase - 2.0f * w - h));
        }
        dl->AddCircleFilled(streamPt, 7.0f, IM_COL32(255, 210, 110, (int)(220 * intensity)), 12);
        dl->AddCircleFilled(streamPt, 3.5f, IM_COL32(255, 255, 255, (int)(255 * intensity)), 10);
    } else {
        dl->AddRectFilled(p1, p2, IM_COL32(34, 22, 68, (int)(48 * intensity)), rounding);
        dl->AddRect(p1, p2, IM_COL32(175, 125, 255, (int)(52 * intensity)), rounding, 0, 1.1f);
    }
}

static void DrawGlassFrameBorder(ImDrawList* dl, ImVec2 p1, ImVec2 p2, float rounding, float alpha) {
    float t  = ImGui::GetTime();
    float W  = p2.x - p1.x;
    float H  = p2.y - p1.y;
    float perimeter = 2.0f * (W + H);

    float pulse = 0.55f + 0.45f * sinf(t * 2.0f);
    dl->AddRect(ImVec2(p1.x - 4, p1.y - 4), ImVec2(p2.x + 4, p2.y + 4),
                IM_COL32(145, 75, 255, (int)(36 * alpha * pulse)),
                rounding + 4.0f, 0, 5.0f);

    dl->AddRect(p1, p2, IM_COL32(175, 120, 255, (int)(135 * alpha)), rounding, 0, 1.8f);
    dl->AddRect(ImVec2(p1.x + 1.5f, p1.y + 1.5f), ImVec2(p2.x - 1.5f, p2.y - 1.5f),
                IM_COL32(255, 220, 140, (int)(36 * alpha)), rounding - 1.5f, 0, 1.0f);

    const int streamCount = 2;
    for (int si = 0; si < streamCount; si++) {
        float phase = fmodf(t * 0.16f + (float)si * 0.50f, 1.0f) * perimeter;

        const int tailSegments = 16;
        for (int i = 0; i < tailSegments; i++) {
            float tailOffset = (float)i * 4.5f;
            float p = phase - tailOffset;
            if (p < 0.0f) p += perimeter;

            ImVec2 pt;
            if (p < W) {
                pt = ImVec2(p1.x + p, p1.y);
            } else if (p < W + H) {
                pt = ImVec2(p2.x, p1.y + (p - W));
            } else if (p < 2.0f * W + H) {
                pt = ImVec2(p2.x - (p - W - H), p2.y);
            } else {
                pt = ImVec2(p1.x, p2.y - (p - 2.0f * W - H));
            }

            float fade = 1.0f - ((float)i / (float)tailSegments);
            float radius = (4.5f * fade) + 1.0f;
            int a = (int)(225.0f * fade * alpha);

            ImU32 c = (i == 0)
                ? IM_COL32(255, 255, 255, a)
                : (si == 0 ? IM_COL32(248, 198, 92, a) : IM_COL32(168, 102, 255, a));
            dl->AddCircleFilled(pt, radius, c, 10);
        }
    }

    float cs = 10.0f;
    float ca = (int)(195 * alpha * (0.65f + 0.35f * sinf(t * 2.5f)));
    ImU32 cornerCol = IM_COL32(248, 198, 92, (int)ca);
    dl->AddLine(ImVec2(p1.x + rounding * 0.5f, p1.y), ImVec2(p1.x + rounding * 0.5f + cs, p1.y), cornerCol, 2.2f);
    dl->AddLine(ImVec2(p1.x, p1.y + rounding * 0.5f), ImVec2(p1.x, p1.y + rounding * 0.5f + cs), cornerCol, 2.2f);
    dl->AddLine(ImVec2(p2.x - rounding * 0.5f, p1.y), ImVec2(p2.x - rounding * 0.5f - cs, p1.y), cornerCol, 2.2f);
    dl->AddLine(ImVec2(p2.x, p1.y + rounding * 0.5f), ImVec2(p2.x, p1.y + rounding * 0.5f + cs), cornerCol, 2.2f);
    dl->AddLine(ImVec2(p1.x + rounding * 0.5f, p2.y), ImVec2(p1.x + rounding * 0.5f + cs, p2.y), cornerCol, 2.2f);
    dl->AddLine(ImVec2(p1.x, p2.y - rounding * 0.5f), ImVec2(p1.x, p2.y - rounding * 0.5f - cs), cornerCol, 2.2f);
    dl->AddLine(ImVec2(p2.x - rounding * 0.5f, p2.y), ImVec2(p2.x - rounding * 0.5f - cs, p2.y), cornerCol, 2.2f);
    dl->AddLine(ImVec2(p2.x, p2.y - rounding * 0.5f), ImVec2(p2.x, p2.y - rounding * 0.5f - cs), cornerCol, 2.2f);
}

static void DrawNavIcon(ImDrawList* dl, int iconId, ImVec2 center, float s, ImU32 col) {
    s *= 1.35f;
    if (iconId == 0) {
        dl->AddCircle(center, s * 0.85f, col, 28, 2.4f);
        dl->AddCircle(center, s * 0.45f, col, 22, 2.0f);
        dl->AddCircleFilled(center, s * 0.16f, col, 12);
        dl->AddLine(ImVec2(center.x + s * 0.45f, center.y - s * 0.45f), ImVec2(center.x + s * 1.05f, center.y - s * 1.05f), col, 2.2f);
        dl->AddTriangleFilled(ImVec2(center.x + s * 1.0f, center.y - s * 1.26f), ImVec2(center.x + s * 1.26f, center.y - s * 1.0f), ImVec2(center.x + s * 0.82f, center.y - s * 0.82f), col);
    } else if (iconId == 1) {
        dl->AddTriangle(ImVec2(center.x - s * 0.45f, center.y - s * 0.72f), ImVec2(center.x - s * 0.45f, center.y + s * 0.72f), ImVec2(center.x + s * 0.74f, center.y), col, 2.3f);
        dl->AddLine(ImVec2(center.x - s * 0.9f, center.y + s * 0.9f), ImVec2(center.x + s * 0.92f, center.y - s * 0.9f), col, 2.0f);
    } else if (iconId == 2) {
        for (int i = 0; i < 3; i++) {
            float y = center.y - s * 0.48f + i * s * 0.46f;
            dl->AddQuad(ImVec2(center.x, y - s * 0.24f), ImVec2(center.x + s * 0.85f, y), ImVec2(center.x, y + s * 0.24f), ImVec2(center.x - s * 0.85f, y), col, 2.1f);
        }
    } else if (iconId == 3) {
        dl->AddCircle(center, s * 0.5f, col, 16, 2.0f);
        for (int i = 0; i < 6; i++) {
            float a = i * (IM_PI / 3.0f);
            dl->AddLine(ImVec2(center.x + cosf(a)*s*0.5f, center.y + sinf(a)*s*0.5f), ImVec2(center.x + cosf(a)*s*0.85f, center.y + sinf(a)*s*0.85f), col, 2.2f);
        }
    } else {
        dl->AddCircleFilled(center, s * 0.86f, col, 24);
        dl->AddText(ImVec2(center.x - 3.3f, center.y - ImGui::GetFontSize() * 0.56f), IM_COL32(14, 10, 28, 240), "i");
    }
}

static bool SidebarButton(const char* label, int iconId, bool selected, float width, float height, int tabIndex = -1) {
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    const float innerPad = 12.0f;
    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImVec2(width - 14.0f, height);

    const ImRect bb(pos, pos + size);
    ItemSize(size, style.FramePadding.y);
    if (!ItemAdd(bb, id)) return false;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held);

    static std::map<ImGuiID, float> hoverAnim;
    float& animT = hoverAnim[id];
    float targetT = (selected || hovered) ? 1.0f : 0.0f;
    animT += (targetT - animT) * g.IO.DeltaTime * 14.0f;

    ImDrawList* dl = window->DrawList;
    float rounding = ImMin(18.0f, height * 0.38f);

    if (!selected && animT > 0.05f) {
        DrawLiquidGlass(dl, bb.Min, bb.Max, rounding, 0.55f + animT * 0.65f, selected);
    }

    float textY = bb.Min.y + (size.y - g.FontSize) * 0.5f;
    float slide = 4.0f * animT;
    ImU32 iconCol = selected ? Theme::CyanAccent : IM_COL32(215, 202, 242, (int)(175 + 70 * animT));
    ImU32 textCol = selected ? Theme::TextPrimary : IM_COL32(210, 198, 236, (int)(190 + 55 * animT));

    float iconX = width < 150.0f
        ? bb.Min.x + size.x * 0.5f
        : bb.Min.x + innerPad + 18.0f + slide;
    DrawNavIcon(dl, iconId, ImVec2(iconX, bb.Min.y + size.y * 0.5f), 8.3f, iconCol);
    if (width >= 150.0f) {
        ImVec2 textPos(bb.Min.x + innerPad + 46.0f + slide, textY);
        dl->PushClipRect(ImVec2(textPos.x, bb.Min.y), ImVec2(bb.Max.x - innerPad, bb.Max.y), true);
        dl->AddText(textPos, textCol, label);
        dl->PopClipRect();
    }

    return pressed;
}

static bool ToggleSwitch(const char* label, bool* v) {
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    float width = 110.0f;
    float height = 55.0f;
    float radius = height * 0.5f;

    ImVec2 pos = window->DC.CursorPos;
    float rowH = 110.0f;
    ImVec2 size = ImVec2(GetContentRegionAvail().x, rowH);

    SetCursorScreenPos(pos);
    char btnId[64];
    snprintf(btnId, sizeof(btnId), "##%s_tgl_btn", label);
    bool pressed = InvisibleButton(btnId, size);

    if (pressed) {
        *v = !*v;
    }

    bool hovered = IsItemHovered();

    static std::map<ImGuiID, float> switchAnim;
    float& animT = switchAnim[id];
    float targetT = *v ? 1.0f : 0.0f;
    animT += (targetT - animT) * g.IO.DeltaTime * 14.0f;

    ImDrawList* dl = window->DrawList;
    float rowRound = 16.0f;
    ImU32 rowFill = hovered ? IM_COL32(64, 42, 118, 72) : IM_COL32(48, 30, 92, 48);
    dl->AddRectFilled(pos, pos + size, rowFill, rowRound);
    dl->AddRect(pos, pos + size, IM_COL32(185, 135, 255, hovered ? 92 : 52), rowRound, 0, 1.2f);
    dl->AddRectFilledMultiColor(pos, ImVec2(pos.x + size.x, pos.y + size.y * 0.45f),
        IM_COL32(255, 240, 210, hovered ? 26 : 16), IM_COL32(185, 130, 255, hovered ? 16 : 10),
        IM_COL32(255, 255, 255, 0), IM_COL32(255, 255, 255, 0));

    ImVec2 togglePos = ImVec2(pos.x + size.x - width - 20.0f, pos.y + (size.y - height) * 0.5f);
    ImVec2 toggleEnd = ImVec2(togglePos.x + width, togglePos.y + height);

    ImU32 trackCol = ImColor(ImLerp(ImVec4(24/255.f, 15/255.f, 44/255.f, 0.96f), ImVec4(152/255.f, 82/255.f, 255/255.f, 1.0f), animT));
    dl->AddRectFilled(togglePos, toggleEnd, trackCol, radius);
    dl->AddRect(togglePos, toggleEnd, IM_COL32(248, 198, 92, (int)(65 + 95 * animT)), radius, 0, 1.2f);
    if (animT > 0.2f) {
        dl->AddRect(ImVec2(togglePos.x - 2, togglePos.y - 2), ImVec2(toggleEnd.x + 2, toggleEnd.y + 2),
                    IM_COL32(175, 110, 255, (int)(44 * animT)), radius + 2.0f, 0, 2.2f);
    }

    const char* stateText = *v ? O("ON") : O("OFF");
    ImVec2 stateSz = CalcTextSize(stateText);
    float stateX = *v ? togglePos.x + 16.0f : toggleEnd.x - stateSz.x - 16.0f;
    dl->AddText(ImVec2(stateX, togglePos.y + (height - stateSz.y) * 0.5f), *v ? Theme::CyanAccent : Theme::TextMuted, stateText);

    float knobX = togglePos.x + radius + (width - height) * animT;
    float knobY = togglePos.y + radius;
    float knobR = radius - 5.0f;

    dl->AddCircleFilled(ImVec2(knobX + 1, knobY + 2), knobR, IM_COL32(12, 4, 28, 96));
    dl->AddCircleFilled(ImVec2(knobX, knobY), knobR, IM_COL32(252, 248, 255, 255));
    dl->AddCircle(ImVec2(knobX, knobY), knobR, IM_COL32(248, 198, 92, (int)(90 + 110 * animT)), 24, 1.3f);
    dl->AddCircleFilled(ImVec2(knobX - knobR * 0.25f, knobY - knobR * 0.28f), knobR * 0.28f, IM_COL32(255, 255, 255, 160));

    dl->AddText(ImVec2(pos.x + 20.0f, pos.y + (size.y - ImGui::GetFontSize()) * 0.5f), Theme::TextPrimary, label);

    SetCursorScreenPos(ImVec2(pos.x, pos.y + rowH + 14.0f));
    return pressed;
}

static bool CustomSliderInt(const char* label, int* v, int v_min, int v_max) {
    bool changed = false;
    float pad    = 18.0f;

    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems) return false;

    float frameH = GetFrameHeight();
    float fH     = GetFontSize();
    float labelH = fH + 20.0f;
    float trackH = frameH + 20.0f;
    float gapBot = 12.0f;
    float rowH   = labelH + trackH + gapBot;

    ImVec2 pos    = GetCursorScreenPos();
    ImVec2 winCur = GetCursorPos();
    float  avW    = GetContentRegionAvail().x;
    ImDrawList* dl = window->DrawList;

    ImVec2 c0(pos.x, pos.y);
    ImVec2 c1(pos.x + avW, pos.y + labelH + trackH);
    dl->AddRectFilled(c0, c1, IM_COL32(28, 18, 56, 105), 18.0f);
    dl->AddRect(c0, c1, IM_COL32(185, 130, 255, 82), 18.0f, 0, 1.4f);
    dl->AddRectFilledMultiColor(c0, ImVec2(c1.x, c0.y + labelH),
        IM_COL32(255, 235, 195, 24), IM_COL32(185, 130, 255, 24),
        IM_COL32(255, 255, 255, 0), IM_COL32(255, 255, 255, 0));
    dl->AddLine(ImVec2(c0.x + pad, c0.y + labelH),
                ImVec2(c1.x - pad, c0.y + labelH), IM_COL32(175, 120, 255, 48), 1.0f);

    dl->AddText(ImVec2(c0.x + pad, c0.y + (labelH - fH) * 0.5f), Theme::TextPrimary, label);
    char valBuf[32]; snprintf(valBuf, 32, "%d", *v);
    ImVec2 vs = CalcTextSize(valBuf);
    dl->AddText(ImVec2(c1.x - vs.x - pad, c0.y + (labelH - fH) * 0.5f), Theme::CyanAccent, valBuf);

    float sliderOffY = labelH + (trackH - frameH) * 0.5f;
    SetCursorPos(ImVec2(winCur.x + pad, winCur.y + sliderOffY));
    PushItemWidth(avW - pad * 2.0f);
    PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
    PushStyleVar(ImGuiStyleVar_GrabRounding,  10.0f);
    PushStyleColor(ImGuiCol_FrameBg,         IM_COL32(18, 12, 38, 215));
    PushStyleColor(ImGuiCol_FrameBgHovered,  IM_COL32(36, 22, 68, 225));
    PushStyleColor(ImGuiCol_FrameBgActive,   IM_COL32(52, 30, 92, 240));
    PushStyleColor(ImGuiCol_SliderGrab,      IM_COL32(248, 198, 92, 252));
    PushStyleColor(ImGuiCol_SliderGrabActive,IM_COL32(255, 226, 145, 255));

    char sid[64]; snprintf(sid, 64, "##%s_si", label);
    changed = SliderInt(sid, v, v_min, v_max, "");

    PopStyleColor(5); PopStyleVar(2); PopItemWidth();

    SetCursorPos(ImVec2(winCur.x, winCur.y + rowH));
    return changed;
}

static bool CustomSliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.2f") {
    bool changed = false;
    float pad    = 18.0f;

    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems) return false;

    float frameH = GetFrameHeight();
    float fH     = GetFontSize();
    float labelH = fH + 20.0f;
    float trackH = frameH + 20.0f;
    float gapBot = 12.0f;
    float rowH   = labelH + trackH + gapBot;

    ImVec2 pos    = GetCursorScreenPos();
    ImVec2 winCur = GetCursorPos();
    float  avW    = GetContentRegionAvail().x;
    ImDrawList* dl = window->DrawList;

    ImVec2 c0(pos.x, pos.y);
    ImVec2 c1(pos.x + avW, pos.y + labelH + trackH);
    dl->AddRectFilled(c0, c1, IM_COL32(28, 18, 56, 105), 18.0f);
    dl->AddRect(c0, c1, IM_COL32(185, 130, 255, 82), 18.0f, 0, 1.4f);
    dl->AddRectFilledMultiColor(c0, ImVec2(c1.x, c0.y + labelH),
        IM_COL32(255, 235, 195, 24), IM_COL32(185, 130, 255, 24),
        IM_COL32(255, 255, 255, 0), IM_COL32(255, 255, 255, 0));
    dl->AddLine(ImVec2(c0.x + pad, c0.y + labelH),
                ImVec2(c1.x - pad, c0.y + labelH), IM_COL32(175, 120, 255, 48), 1.0f);

    dl->AddText(ImVec2(c0.x + pad, c0.y + (labelH - fH) * 0.5f), Theme::TextPrimary, label);

    char valBuf[32]; snprintf(valBuf, 32, format, *v);
    ImVec2 vs = CalcTextSize(valBuf);
    dl->AddText(ImVec2(c1.x - vs.x - pad, c0.y + (labelH - fH) * 0.5f), Theme::CyanAccent, valBuf);

    float sliderOffY = labelH + (trackH - frameH) * 0.5f;
    SetCursorPos(ImVec2(winCur.x + pad, winCur.y + sliderOffY));
    PushItemWidth(avW - pad * 2.0f);
    PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
    PushStyleVar(ImGuiStyleVar_GrabRounding,  10.0f);
    PushStyleColor(ImGuiCol_FrameBg,         IM_COL32(18, 12, 38, 215));
    PushStyleColor(ImGuiCol_FrameBgHovered,  IM_COL32(36, 22, 68, 225));
    PushStyleColor(ImGuiCol_FrameBgActive,   IM_COL32(52, 30, 92, 240));
    PushStyleColor(ImGuiCol_SliderGrab,      IM_COL32(248, 198, 92, 252));
    PushStyleColor(ImGuiCol_SliderGrabActive,IM_COL32(255, 226, 145, 255));

    char sid[64]; snprintf(sid, 64, "##%s_sf", label);
    changed = SliderFloat(sid, v, v_min, v_max, "");

    PopStyleColor(5); PopStyleVar(2); PopItemWidth();

    SetCursorPos(ImVec2(winCur.x, winCur.y + rowH));
    return changed;
}

static bool GlassSegmentedControl(const char* label, int* current, const std::vector<std::string>& items) {
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;

    bool changed = false;
    int count = (int)items.size();
    if (count <= 0) return false;

    float rowH = 110.0f;
    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImVec2(GetContentRegionAvail().x, rowH);

    float labelWidth = 0.0f;
    ImDrawList* dl = window->DrawList;
    float rowRound = 16.0f;

    float trackX1 = pos.x + 16.0f;
    float trackX2 = pos.x + size.x - 16.0f;
    float trackW = trackX2 - trackX1;
    float segW = trackW / (float)count;
    float segH = 75.0f;
    float segY = pos.y + (rowH - segH) * 0.5f;

    if (label[0] != '#') {
        rowH = 150.0f;
        size.y = rowH;
        segY = pos.y + 60.0f;
    }

    dl->AddRectFilled(pos, pos + size, IM_COL32(48, 30, 92, 48), rowRound);
    dl->AddRect(pos, pos + size, IM_COL32(185, 135, 255, 52), rowRound, 0, 1.2f);

    if (label[0] != '#') {
        dl->AddText(ImVec2(pos.x + 16.0f, pos.y + 18.0f), Theme::TextPrimary, label);
    }

    ItemSize(size, style.FramePadding.y);
    const ImRect bb(pos, pos + size);
    if (!ItemAdd(bb, window->GetID(label))) return false;

    for (int i = 0; i < count; i++) {
        ImVec2 segMin(trackX1 + i * segW + 3.0f, segY);
        ImVec2 segMax(segMin.x + segW - 6.0f, segY + segH);

        char btnId[64];
        snprintf(btnId, sizeof(btnId), "##%s_seg_btn_%d", label, i);

        SetCursorScreenPos(segMin);
        PushStyleColor(ImGuiCol_Button, IM_COL32(0,0,0,0));
        PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(0,0,0,0));
        PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(0,0,0,0));

        if (Button(btnId, ImVec2(segW - 6.0f, segH))) {
            if (*current != i) {
                *current = i;
                changed = true;
            }
        }
        PopStyleColor(3);

        bool selected = (*current == i);
        bool hovered = IsItemHovered();

        if (selected) {
            DrawLiquidGlass(dl, segMin, segMax, 12.0f, 1.0f, true);
        } else if (hovered) {
            dl->AddRectFilled(segMin, segMax, IM_COL32(120, 75, 210, 56), 12.0f);
            dl->AddRect(segMin, segMax, IM_COL32(185, 135, 255, 72), 12.0f, 0, 1.0f);
        } else {
            dl->AddRectFilled(segMin, segMax, IM_COL32(22, 14, 42, 155), 12.0f);
            dl->AddRect(segMin, segMax, IM_COL32(185, 135, 255, 36), 12.0f, 0, 1.0f);
        }

        ImVec2 txtSz = CalcTextSize(items[i].c_str());
        ImU32 txtCol = selected ? Theme::CyanAccent : Theme::TextMuted;
        dl->AddText(ImVec2(segMin.x + (segW - 6.0f - txtSz.x) * 0.5f, segY + (segH - txtSz.y) * 0.5f), txtCol, items[i].c_str());
    }

    SetCursorScreenPos(ImVec2(pos.x, pos.y + rowH + 14.0f));
    return changed;
}

static void InfoRow(const char* label, const char* value, bool highlight = false) {
    ImGuiWindow* window = GetCurrentWindow();
    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImVec2(GetContentRegionAvail().x, 62.0f);
    ImRect bb(pos, pos + size);
    ItemSize(size, 0.0f);
    if (!ItemAdd(bb, window->GetID(label))) return;
    ImDrawList* dl = window->DrawList;
    dl->AddRectFilled(bb.Min, bb.Max, IM_COL32(52, 32, 96, 48), 14.0f);
    dl->AddRect(bb.Min, bb.Max, IM_COL32(185, 135, 255, 48), 14.0f, 0, 1.0f);
    float textY = bb.Min.y + (62.0f - ImGui::GetFontSize()) * 0.5f;
    dl->AddText(ImVec2(bb.Min.x + 15, textY), Theme::TextMuted, label);
    ImVec2 valueSz = CalcTextSize(value);
    ImU32 col = highlight ? Theme::CyanAccent : Theme::TextPrimary;
    dl->AddText(ImVec2(bb.Max.x - valueSz.x - 15, textY), col, value);
}

INLINE void DrawAutoQueue() {
    if (IsLoggedIn()) {
        static std::chrono::steady_clock::time_point last_call_time;
        static std::chrono::steady_clock::time_point countdown_start;
        static bool counting = false;

        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last_call_time).count() > 500) {
            counting = false;
        }
        last_call_time = now;

        if (!counting) {
            counting = true;
            countdown_start = now;
        }

        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - countdown_start).count();
        int remaining_ms = 3000 - elapsed;

        if (remaining_ms <= 0) {
            if (sharedMenuManager.getMenuStateId() == 13) PopMenuState(13);
            StartLastMatch();
            counting = false;
            return;
        }

        SetNextWindowPos(ImVec2(Width / 2.0f, Height / 2.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        SetNextWindowSize(ImVec2(360, 260), ImGuiCond_Always);
        PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.06f, 0.04f, 0.14f, 0.97f));
        PushStyleVar(ImGuiStyleVar_WindowRounding, 20.0f);

        if (Begin(O("##AutoQueue"), nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings)) {
            ImDrawList* dl = GetWindowDrawList();
            ImVec2 winPos = GetWindowPos();
            ImVec2 winSize = GetWindowSize();

            DrawLiquidGlass(dl, winPos, ImVec2(winPos.x + winSize.x, winPos.y + winSize.y), 20.0f, 1.0f, true);

            ImVec2 titleSize = CalcTextSize(O("Auto Queue"));
            dl->AddText(ImVec2(winPos.x + (winSize.x - titleSize.x) * 0.5f, winPos.y + 22), Theme::TextPrimary, O("Auto Queue"));

            SetCursorPosY(90);
            SetWindowFontScale(3.5f);
            std::string count_str = std::to_string((remaining_ms / 1000) + 1);
            auto text_size = CalcTextSize(count_str.c_str());
            SetCursorPosX((winSize.x - text_size.x) * 0.5f);
            TextColored(ImVec4(0.97f, 0.78f, 0.36f, 1.0f), "%s", count_str.c_str());
            SetWindowFontScale(1.0f);

            SetCursorPosY(winSize.y - 70);
            SetCursorPosX(25);
            if (Button(O("Cancel"), ImVec2(winSize.x - 50, 48))) {
                persistent_bool[O("bAutoQueue")] = false;
                counting = false;
            }
            End();
        }
        PopStyleVar();
        PopStyleColor();
    }
}

static ImU32 GetBallColor32(int i, float lineAlpha, bool isScanning) {
    static const ImU32 ballColors[] = {
        IM_COL32(255, 255, 255, 255),
        IM_COL32(254, 228, 0,   255),
        IM_COL32(0,   89,  179, 255),
        IM_COL32(216, 0,   0,   255),
        IM_COL32(102, 0,   153, 255),
        IM_COL32(255, 127, 0,   255),
        IM_COL32(0,   143, 0,   255),
        IM_COL32(128, 0,   0,   255),
        IM_COL32(20,  20,  20,  255),
        IM_COL32(254, 228, 0,   255),
        IM_COL32(0,   89,  179, 255),
        IM_COL32(216, 0,   0,   255),
        IM_COL32(102, 0,   153, 255),
        IM_COL32(255, 127, 0,   255),
        IM_COL32(0,   143, 0,   255),
        IM_COL32(128, 0,   0,   255)
    };

    ImU32 baseCol = ballColors[i % 16];
    ImColor col = ImColor(baseCol);

    if (persistent_int[O("iLineStyle")] == 2 && persistent_int.count(O("iColorMode"))) {
        int mode = persistent_int[O("iColorMode")];
        if (mode == 1 && i != 0) {
            float h, s, v;
            ImGui::ColorConvertRGBtoHSV(col.Value.x, col.Value.y, col.Value.z, h, s, v);
            if (v > 0.1f) {
                if (s > 0.1f) s = ImMin(s * 1.5f, 1.0f);
                v = ImMin(v * 1.5f, 1.0f);
            }
            ImGui::ColorConvertHSVtoRGB(h, s, v, col.Value.x, col.Value.y, col.Value.z);
        } else if (mode == 2 && i != 0) {
            static const ImU32 cyberpunkColors[16] = {
                IM_COL32(255, 255, 255, 255), IM_COL32(255, 255, 0,   255),
                IM_COL32(0,   255, 255, 255), IM_COL32(255, 30,  30,  255),
                IM_COL32(138, 43,  226, 255), IM_COL32(255, 100, 0,   255),
                IM_COL32(57,  255, 20,  255), IM_COL32(160, 10,  10,  255),
                IM_COL32(110, 110, 110, 255), IM_COL32(255, 255, 0,   255),
                IM_COL32(0,   255, 255, 255), IM_COL32(255, 30,  30,  255),
                IM_COL32(138, 43,  226, 255), IM_COL32(255, 100, 0,   255),
                IM_COL32(57,  255, 20,  255), IM_COL32(160, 10,  10,  255)
            };
            col = ImColor(cyberpunkColors[i % 16]);
        }
    }

    col.Value.w = isScanning ? 1.0f : lineAlpha;
    if (i == 0) {
        float oldAlpha = col.Value.w;
        col = ImColor(255, 255, 255);
        col.Value.w = oldAlpha;
    } else if (!isScanning && AutoPlay::g_CurrentCandidate.idx == i) {
        if (persistent_int[O("iLineStyle")] != 2) {
            col = ImColor(255, 215, 0);
        }
        col.Value.w = isScanning ? 1.0f : lineAlpha;
    }

    return (ImU32)col;
}

static float GetBallLineThickness(int i, bool isScanning) {
    float lineThick = (float)persistent_int[O("iLineThickness")];
    if (isScanning && lineThick < 2.0f) lineThick = 2.0f;
    else if (lineThick < 1.0f) lineThick = 1.0f;

    if (i == 0) {
        if (isScanning) lineThick += 1.0f;
    } else if (!isScanning && AutoPlay::g_CurrentCandidate.idx == i) {
        lineThick += 1.0f;
    }
    return lineThick;
}

INLINE void DrawESP(ImDrawList* draw) {
    if (IsLoggedIn()) {
        if (!sharedGameManager) return;
        UpdateScreenTable();
        if (!g_Vault.is_loaded) return;

        sharedDirector = F(ptr, libmain + (g_Vault.v[4] ^ XOR_KEY));
        if (!sharedDirector) return;
        sharedUserInfo = F(ptr, libmain + (g_Vault.v[0] ^ XOR_KEY));
        if (!sharedUserInfo) return;
        F(bool, sharedUserInfo + 0x340) = true;
        sharedMainManager = F(ptr, libmain + (g_Vault.v[7] ^ XOR_KEY));
        if (!sharedMainManager) return;

        sharedMenuManager = F(ptr, libmain + (g_Vault.v[2] ^ XOR_KEY));
        if (!sharedMenuManager) return;

        MainStateManager mainStateManager = sharedMainManager.mStateManager;
        if (!mainStateManager) return;
        if (!mainStateManager.isInGame()) {
            if (persistent_bool[O("bAutoQueue")]) {
                if (!sharedMenuManager.isInQueue()) DrawAutoQueue();
            }
            return;
        }

        auto visualCue = sharedGameManager.mVisualCue();
        Ball::Classification myclass = sharedGameManager.getPlayerClassification();

        Table table = sharedGameManager.mTable;
        if (!table) return;

        auto tableProperties = table.mTableProperties();
        if (!tableProperties) return;

        auto& pockets = tableProperties.mPockets();
        GameStateManager gameStateManager = sharedGameManager.mStateManager;
        if (!gameStateManager) return;

        AutoPlay::Update();

        auto stateId = gameStateManager.getCurrentStateId();
        if (stateId == 4 && (AutoPlay::currentMode == AutoPlay::MODE_OFF || AutoPlay::state != AutoPlay::SCANNING)) {
            if (AutoPlay::bCueBallIsMovingOrDragging) {
            } else if (AutoPlay::state == AutoPlay::NOMINATING || AutoPlay::state == AutoPlay::NOMINATING_HUMAN) {
                gPrediction->determineShotResult(false, AutoPlay::pendingShotAngle, AutoPlay::pendingShotPower, sharedGameManager.getShotSpin(), AutoPlay::g_CurrentCandidate);
            } else if (AutoPlay::g_PredictionLocked && AutoPlay::g_CurrentCandidate.idx != -1) {
                gPrediction->determineShotResult(false, AutoPlay::targetAngle, AutoPlay::pendingShotPower, sharedGameManager.getShotSpin(), AutoPlay::g_CurrentCandidate);
            } else {
                gPrediction->determineShotResult(false, sharedGameManager.mVisualCue().getShotAngle(), sharedGameManager.mVisualCue().getShotPower(), sharedGameManager.getShotSpin(), AutoPlay::g_CurrentCandidate);
            }
        }
        if (stateId == 6 || stateId == 7 || stateId == 8) return;

        {
            float pocketSize = persistent_float[O("fESP_PocketSize")];
            for (int i = 0; i < 6; i++) {
                if (Prediction::pocketStatus[i]) {
                    auto screenPos = WorldToScreen(pockets[i]);
                    draw->AddCircle(ImVec2(screenPos.x, screenPos.y), pocketSize, IM_COL32(0, 255, 100, 255), 0, 5.0f);
                } else if (persistent_bool[O("bESP_DrawPockets")]) {
                    auto screenPos = WorldToScreen(pockets[i]);
                    draw->AddCircle(ImVec2(screenPos.x, screenPos.y), pocketSize, IM_COL32(255, 180, 0, 255), 0, 3.0f);
                }
            }
        }

        bool showLines = persistent_bool[O("bESP_DrawPredictionLine")];
        if (showLines && !persistent_bool[O("bPredictionAfterShot")]) {
            if (AutoPlay::AreBallsMoving() || !gameStateManager.isPlayerTurn()) {
                showLines = false;
            }
        }

        if (showLines) {
            float lineAlpha = persistent_float[O("fESP_LineAlpha")];
            float ballSize = persistent_float[O("fESP_BallSize")];
            float startPointSize = persistent_float[O("fESP_StartPointSize")];
            bool isScanning = AutoPlay::currentMode != AutoPlay::MODE_OFF && AutoPlay::state == AutoPlay::SCANNING;

            for (int i = 0; i < gPrediction->guiData.ballsCount; i++) {
                if (isScanning && !AutoPlay::bShowAutoPlayLines) break;
                auto& ball = gPrediction->guiData.balls[i];

                if (ball.initialPosition != ball.predictedPosition) {
                    ImU32 col32 = GetBallColor32(i, lineAlpha, isScanning);
                    float lineThick = GetBallLineThickness(i, isScanning);
                    bool isCyberpunk = (persistent_int[O("iLineStyle")] == 2 &&
                                        persistent_int.count(O("iColorMode")) &&
                                        persistent_int[O("iColorMode")] == 2);

                    auto DrawSegment = [&](ImVec2 a, ImVec2 b) {
                        if (isCyberpunk) {
                            ImVec4 c = ImGui::ColorConvertU32ToFloat4(col32);
                            ImU32 glow1 = IM_COL32((int)(c.x*255), (int)(c.y*255), (int)(c.z*255), 30);
                            ImU32 glow2 = IM_COL32((int)(c.x*255), (int)(c.y*255), (int)(c.z*255), 65);
                            draw->AddLine(a, b, glow1, lineThick * 2.5f);
                            draw->AddLine(a, b, glow2, lineThick * 1.5f);
                            draw->AddLine(a, b, col32, lineThick);
                        } else {
                            draw->AddLine(a, b, col32, lineThick);
                        }
                    };

                    auto FixJointCrack = [&](ImVec2 p) {
                        if (isCyberpunk) {
                            ImVec4 c = ImGui::ColorConvertU32ToFloat4(col32);
                            ImU32 glow1 = IM_COL32((int)(c.x*255), (int)(c.y*255), (int)(c.z*255), 30);
                            ImU32 glow2 = IM_COL32((int)(c.x*255), (int)(c.y*255), (int)(c.z*255), 65);
                            draw->AddCircleFilled(p, lineThick * 2.5f * 0.5f, glow1);
                            draw->AddCircleFilled(p, lineThick * 1.5f * 0.5f, glow2);
                            draw->AddCircleFilled(p, lineThick * 0.5f, col32);
                        } else {
                            draw->AddCircleFilled(p, lineThick * 0.5f, col32);
                        }
                    };

                    ImVec2 curPos = WorldToScreen(ball.initialPosition);
                    if (ball.positions.size() > 1) {
                        ImVec2 prevDir = {0.0f, 0.0f};
                        for (size_t pi = 1; pi < ball.positions.size(); pi++) {
                            const auto& wp = ball.positions[pi];
                            if (wp == ball.initialPosition && pi == 1) continue;
                            ImVec2 nextPos = WorldToScreen(wp);
                            float dx = nextPos.x - curPos.x, dy = nextPos.y - curPos.y;
                            float lenSq = dx*dx + dy*dy;
                            if (lenSq >= 2.25f) {
                                DrawSegment(curPos, nextPos);
                                float len = sqrtf(lenSq);
                                ImVec2 curDir = {dx / len, dy / len};
                                if (prevDir.x != 0.0f || prevDir.y != 0.0f) {
                                    float dotProd = prevDir.x * curDir.x + prevDir.y * curDir.y;
                                    if (dotProd < 0.999f) FixJointCrack(curPos);
                                    if (persistent_bool[O("bESP_BounceMarkers")] && dotProd < 0.96f) {
                                        draw->AddCircleFilled(curPos, 10.0f, col32);
                                    }
                                }
                                prevDir = curDir;
                                curPos = nextPos;
                            }
                        }
                    }
                    ImVec2 endPos = WorldToScreen(ball.predictedPosition);
                    if (curPos.x != endPos.x || curPos.y != endPos.y) {
                        DrawSegment(curPos, endPos);
                    }
                }
            }

            for (int i = 0; i < gPrediction->guiData.ballsCount; i++) {
                if (isScanning && !AutoPlay::bShowAutoPlayLines) break;
                auto& ball = gPrediction->guiData.balls[i];
                bool isDashed = (persistent_int[O("iLineStyle")] == 1) && (i >= 9 && i <= 15);

                if (isDashed && ball.initialPosition != ball.predictedPosition) {
                    bool isTargetGold = (!isScanning && AutoPlay::g_CurrentCandidate.idx == i && persistent_int[O("iLineStyle")] != 2);
                    ImU32 dashColor = isTargetGold ? IM_COL32(20, 20, 20, 255) : IM_COL32(255, 255, 255, 255);
                    float lineThick = GetBallLineThickness(i, isScanning);
                    float whiteThick = ImMax(1.0f, lineThick * 0.45f);

                    ImVec2 curPos = WorldToScreen(ball.initialPosition);
                    float dashPhase = 0.0f;

                    if (ball.positions.size() > 1) {
                        for (size_t pi = 1; pi < ball.positions.size(); pi++) {
                            const auto& wp = ball.positions[pi];
                            if (wp == ball.initialPosition && pi == 1) continue;
                            ImVec2 nextPos = WorldToScreen(wp);
                            float dx = nextPos.x - curPos.x, dy = nextPos.y - curPos.y;
                            if (dx*dx + dy*dy >= 2.25f) {
                                dashPhase = AddDashedLine(draw, curPos, nextPos, dashColor, whiteThick, 22.0f, 18.0f, dashPhase);
                                curPos = nextPos;
                            }
                        }
                    }
                    ImVec2 endPos = WorldToScreen(ball.predictedPosition);
                    if (curPos.x != endPos.x || curPos.y != endPos.y) {
                        AddDashedLine(draw, curPos, endPos, dashColor, whiteThick, 22.0f, 18.0f, dashPhase);
                    }
                }
            }

            for (int i = 0; i < gPrediction->guiData.ballsCount; i++) {
                if (isScanning && !AutoPlay::bShowAutoPlayLines) break;
                auto& ball = gPrediction->guiData.balls[i];

                if (ball.initialPosition != ball.predictedPosition) {
                    ImU32 col32 = GetBallColor32(i, lineAlpha, isScanning);
                    float lineThick = GetBallLineThickness(i, isScanning);
                    bool isDashed = (persistent_int[O("iLineStyle")] == 1) && (i >= 9 && i <= 15);
                    bool isTargetGold = (!isScanning && AutoPlay::g_CurrentCandidate.idx == i && persistent_int[O("iLineStyle")] != 2);
                    ImU32 dashColor = isTargetGold ? IM_COL32(20, 20, 20, 255) : IM_COL32(255, 255, 255, 255);

                    ImVec2 startPos = WorldToScreen(ball.initialPosition);
                    ImVec2 endPos = WorldToScreen(ball.predictedPosition);

                    draw->AddCircle(startPos, startPointSize, col32, 0, lineThick);

                    if (i >= 9 && i <= 15) {
                        if (isDashed) {
                            int num_dashes = 4;
                            float segment_angle = (2.0f * 3.14159265f) / (num_dashes * 2);
                            float circleThick = ImMax(1.0f, lineThick * 0.45f);
                            for (int j = 0; j < num_dashes * 2; j++) {
                                float start_a = j * segment_angle;
                                float end_a = (j + 1) * segment_angle;
                                draw->PathClear();
                                draw->PathArcTo(endPos, ballSize, start_a, end_a, 12);
                                ImU32 segCol = (j % 2 == 0) ? col32 : dashColor;
                                draw->PathStroke(segCol, false, circleThick);
                            }
                        } else {
                            float ringThick = ImMax(1.5f, lineThick * 0.45f);
                            draw->AddCircle(endPos, ballSize, col32, 0, ringThick);
                        }
                    } else {
                        bool isCyberpunkDot = (persistent_int[O("iLineStyle")] == 2 &&
                                               persistent_int.count(O("iColorMode")) &&
                                               persistent_int[O("iColorMode")] == 2);
                        if (isCyberpunkDot) {
                            ImVec4 c = ImGui::ColorConvertU32ToFloat4(col32);
                            ImU32 glowOut = IM_COL32((int)(c.x*255),(int)(c.y*255),(int)(c.z*255), 30);
                            ImU32 glowMid = IM_COL32((int)(c.x*255),(int)(c.y*255),(int)(c.z*255), 65);
                            draw->AddCircleFilled(endPos, ballSize * 1.25f, glowOut);
                            draw->AddCircleFilled(endPos, ballSize * 1.1f, glowMid);
                            draw->AddCircle(endPos, ballSize + 0.5f, IM_COL32(255,255,255,150), 0, 1.0f);
                            draw->AddCircleFilled(endPos, ballSize, col32);
                        } else {
                            draw->AddCircleFilled(endPos, ballSize, col32);
                        }
                    }
                    if (persistent_bool[O("bESP_ShowBallNumbers")]) {
                        draw->AddCircle(endPos, ballSize, IM_COL32(0, 0, 0, 255), 0, 1.5f);
                    }

                    if (AutoPlay::g_CurrentCandidate.idx == i) {
                        draw->AddCircle(endPos, ballSize * 1.5f, IM_COL32(0, 255, 255, 200), 0, 2.0f);
                    }

                    if (persistent_bool[O("bESP_ShowBallNumbers")] && i > 0) {
                        char buf[8];
                        sprintf(buf, "%d", i);
                        float innerCircleRadius = ballSize * 0.65f;
                        draw->AddCircleFilled(endPos, innerCircleRadius, IM_COL32(255, 255, 255, 255));
                        ImFont* font = ImGui::GetFont();
                        float fontSize = ImGui::GetFontSize() * 0.75f;
                        ImVec2 txtSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, buf);
                        ImVec2 txtPos = endPos - (txtSize * 0.5f);
                        draw->AddText(font, fontSize, txtPos, IM_COL32(0, 0, 0, 255), buf);
                    }
                }
            }

            if (AutoPlay::g_CurrentCandidate.idx != -1 && !isScanning) {
                ImVec2 pocketScreenPos = GetPocketScreenPos(AutoPlay::g_CurrentCandidate.pocketIndex);
                float pulse = 5.0f + sin(AutoPlay::nowSec() * 10.0f) * 3.0f;
                draw->AddCircle(pocketScreenPos, pulse, IM_COL32(255, 215, 0, 255), 0, 2.0f);
                draw->AddCircle(pocketScreenPos, ballSize * 1.8f, IM_COL32(0, 255, 255, 180), 0, 1.5f);
            }
        }
    }
}

static void DrawSidebar(float sidebarW, float winH) {
    ImDrawList* dl = GetWindowDrawList();
    ImVec2 winPos = GetWindowPos();

    float winWFull = ImGui::GetWindowWidth();
    dl->AddRectFilledMultiColor(
        winPos,
        ImVec2(winPos.x + winWFull, winPos.y + winH),
        IM_COL32(22, 14, 44, 228),
        IM_COL32(16, 10, 34, 228),
        IM_COL32(12, 8, 26, 235),
        IM_COL32(18, 12, 38, 235)
    );

    float pulse = 0.55f + 0.45f * sinf(ImGui::GetTime() * 1.8f);
    dl->AddLine(ImVec2(winPos.x + sidebarW, winPos.y + 14), ImVec2(winPos.x + sidebarW, winPos.y + winH - 14),
                IM_COL32(248, 198, 92, (int)(32 * pulse)), 1.2f);

    const float headerH = winH * 0.30f;
    const int tabCount = 5;
    const float tabPadX = 10.0f;
    const float tabPadY = 6.0f;
    const float gap = 6.0f;
    const float tabsStartY = headerH + 6.0f;
    float tabsArea = winH - tabsStartY;
    float tabH = (tabsArea - tabPadY * 2.0f - gap * (tabCount - 1)) / (float)tabCount;
    if (tabH < 32.0f) tabH = 32.0f;

    static GLuint logoTex = LoadTextureFromMemory(logo_png, logo_png_len);
    float logoW = sidebarW - 18.0f;
    float logoH_img = headerH - 12.0f;
    float logoY = winPos.y + 6.0f;
    ImVec2 logoMin(winPos.x + (sidebarW - logoW) * 0.5f, logoY);
    ImVec2 logoMax(logoMin.x + logoW, logoMin.y + logoH_img);
    if (logoTex) {
        dl->AddImageRounded((ImTextureID)(intptr_t)logoTex, logoMin, logoMax, ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 255), 14.0f);
        dl->AddRect(logoMin, logoMax, IM_COL32(248, 198, 92, 110), 14.0f, 0, 1.3f);
    } else {
        dl->AddRectFilled(logoMin, logoMax, IM_COL32(42, 24, 84, 150), 14.0f);
        dl->AddRect(logoMin, logoMax, IM_COL32(248, 198, 92, 120), 14.0f, 0, 1.2f);
        ImVec2 fallbackText = CalcTextSize(O("UltimateEngine"));
        dl->AddText(ImVec2(winPos.x + (sidebarW - fallbackText.x) * 0.5f, winPos.y + headerH * 0.42f), Theme::CyanAccent, O("UltimateEngine"));
    }

    {
        ImGuiContext& g = *GImGui;
        ImGuiWindow* w = GetCurrentWindow();
        ImVec2 savedCursor = w->DC.CursorPos;

        for (int i = 0; i <= g_menu.currentTab; i++) {
            SetCursorPos(ImVec2(tabPadX, tabsStartY + tabPadY + i * (tabH + gap)));
        }
        float realAbsY = w->DC.CursorPos.y;
        w->DC.CursorPos = savedCursor;

        float targetCH = tabH;
        if (g_menu.navCapsuleY <= 0.0f) {
            g_menu.navCapsuleY = realAbsY;
            g_menu.navCapsuleH = targetCH;
        } else {
            g_menu.navCapsuleY += (realAbsY - g_menu.navCapsuleY) * g.IO.DeltaTime * 14.0f;
            g_menu.navCapsuleH += (targetCH - g_menu.navCapsuleH) * g.IO.DeltaTime * 14.0f;
        }
    }

    if (g_menu.navCapsuleY > 0.0f && g_menu.navCapsuleH > 0.0f) {
        float navX1 = winPos.x + tabPadX - 2.0f;
        float navX2 = winPos.x + sidebarW - tabPadX + 2.0f;
        float tabRounding = ImMin(18.0f, g_menu.navCapsuleH * 0.38f);
        DrawLiquidGlass(dl, ImVec2(navX1, g_menu.navCapsuleY),
                        ImVec2(navX2, g_menu.navCapsuleY + g_menu.navCapsuleH),
                        tabRounding, 1.05f, true);
    }

    float tabBtnW = sidebarW - tabPadX * 2.0f;
    const char* rawLabels[] = { "ESP", "Auto Play", "Auto Queue", "Extra", "Info" };
    for (int i = 0; i < tabCount; i++) {
        SetCursorPos(ImVec2(tabPadX, tabsStartY + tabPadY + i * (tabH + gap)));
        if (SidebarButton(TR(rawLabels[i]), i, g_menu.currentTab == i, tabBtnW + tabPadX, tabH, i))
            g_menu.currentTab = i;
    }
}

static void DrawResizeHandle(ImDrawList* dl, ImVec2 winPos, float winW, float winH) {
    const float btnSize = 42.0f;
    ImVec2 btnMin(winPos.x + winW - btnSize - 10.0f, winPos.y + winH - btnSize - 10.0f);
    ImVec2 btnMax(btnMin.x + btnSize, btnMin.y + btnSize);

    SetCursorScreenPos(btnMin);
    InvisibleButton(O("##M7ResizeHandle"), ImVec2(btnSize, btnSize));
    bool hovered = IsItemHovered();
    bool active = IsItemActive();

    if (active && IsMouseDragging(0)) {
        ImVec2 delta = ImGui::GetIO().MouseDelta;
        float maxW = ImMax(520.0f, (float)Width - 28.0f);
        float maxH = ImMax(340.0f, (float)Height - 28.0f);
        g_menu.panelWidth = ImClamp(g_menu.panelWidth + delta.x, 420.0f, maxW);
        g_menu.panelHeight = ImClamp(g_menu.panelHeight + delta.y, 300.0f, maxH);
        g_menu.resizing = true;
    } else if (!active) {
        g_menu.resizing = false;
    }

    float pulse = 0.55f + 0.45f * sinf(ImGui::GetTime() * 2.6f);
    int a = g_menu.resizing ? 220 : (hovered ? 160 : 90);

    ImVec2 cornerCenter = ImVec2(winPos.x + winW - 32.0f, winPos.y + winH - 32.0f);

    dl->PathArcTo(cornerCenter, 28.0f, 0.0f, IM_PI * 0.5f, 16);
    dl->PathStroke(IM_COL32(248, 198, 92, (int)(a * (0.6f + 0.4f * pulse))), 0, 3.5f);

    dl->PathLineTo(ImVec2(winPos.x + winW, winPos.y + winH));
    dl->PathArcTo(cornerCenter, 32.0f, 0.0f, IM_PI * 0.5f, 16);
    dl->PathFillConvex(IM_COL32(38, 20, 78, (int)(a * 0.72f)));

    ImVec2 p1(winPos.x + winW - 12.0f, winPos.y + winH - 12.0f);
    ImVec2 p2(winPos.x + winW - 24.0f, winPos.y + winH - 12.0f);
    ImVec2 p3(winPos.x + winW - 12.0f, winPos.y + winH - 24.0f);
    dl->AddLine(p1, p2, IM_COL32(255, 240, 200, a), 1.6f);
    dl->AddLine(p1, p3, IM_COL32(255, 240, 200, a), 1.6f);
}

static void svConfig_Save() {
    save_persistence();
    std::string path = O("/data/user/0/") + PACKAGE_NAME + O("/files/svConfig.txt");
    FILE* f = fopen(path.c_str(), O("w"));
    if (!f) return;
    fprintf(f, O("iLineThickness=%d\n"),  persistent_int[O("iLineThickness")]);
    fprintf(f, O("iMenuSizeOffset=%d\n"), persistent_int[O("iMenuSizeOffset")]);
    fprintf(f, O("iPowerBarSide=%d\n"),   persistent_int[O("iPowerBarSide")]);
    fprintf(f, O("fPowerBarXPercent=%f\n"),      persistent_float[O("fPowerBarXPercent")]);
    fprintf(f, O("fPowerBarYStartPercent=%f\n"), persistent_float[O("fPowerBarYStartPercent")]);
    fprintf(f, O("fPowerBarYEndPercent=%f\n"),   persistent_float[O("fPowerBarYEndPercent")]);
    fclose(f);
}

static void svConfig_Load() {
    load_persistence();
    std::string path = O("/data/user/0/") + PACKAGE_NAME + O("/files/svConfig.txt");
    persistent_int[O("iPowerBarSide")] = 0;
    persistent_float[O("fPowerBarXPercent")] = 0.058f;
    persistent_float[O("fPowerBarYStartPercent")] = 0.32f;
    persistent_float[O("fPowerBarYEndPercent")] = 0.78f;
    FILE* f = fopen(path.c_str(), O("r"));
    if (!f) return;
    char line[64];
    while (fgets(line, sizeof(line), f)) {
        int v = 0;
        float fv = 0.0f;
        if (sscanf(line, O("iLineThickness=%d"),  &v) == 1) { persistent_int[O("iLineThickness")]  = v; continue; }
        if (sscanf(line, O("iMenuSizeOffset=%d"), &v) == 1) { persistent_int[O("iMenuSizeOffset")] = v; continue; }
        if (sscanf(line, O("iPowerBarSide=%d"),   &v) == 1) { persistent_int[O("iPowerBarSide")]   = v; continue; }
        if (sscanf(line, O("fPowerBarXPercent=%f"),      &fv) == 1) { persistent_float[O("fPowerBarXPercent")]      = fv; continue; }
        if (sscanf(line, O("fPowerBarYStartPercent=%f"), &fv) == 1) { persistent_float[O("fPowerBarYStartPercent")]  = fv; continue; }
        if (sscanf(line, O("fPowerBarYEndPercent=%f"),    &fv) == 1) { persistent_float[O("fPowerBarYEndPercent")]    = fv; }
    }
    fclose(f);
}

static void DrawCalculating(ImGuiIO& io) {
    SetNextWindowPos(ImVec2(Width * 0.5f, Height * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    PushStyleColor(ImGuiCol_WindowBg, IM_COL32(14, 10, 28, 242));
    PushStyleColor(ImGuiCol_Border, IM_COL32(248, 198, 92, 255));
    PushStyleVar(ImGuiStyleVar_WindowRounding, 18.0f);
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);

    if (Begin(O("##CalcOverlay"), nullptr,
              ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | 
              ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | 
              ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs)) {
        SetWindowFontScale(1.4f);
        TextColored(ImVec4(0.97f, 0.78f, 0.36f, 1.0f), O("CALCULATING..."));
        SetWindowFontScale(1.0f);
    }
    End();
    PopStyleVar(2);
    PopStyleColor(2);
}

static void DrawContentArea(float sidebarW, float winW, float winH) {
    bool need_save = false;
    ImDrawList* dl = GetWindowDrawList();
    ImVec2 winPos = GetWindowPos();

    ImVec2 bodyPos = ImVec2(winPos.x + sidebarW, winPos.y);
    ImVec2 bodySize = ImVec2(winW - sidebarW, winH);

    float headerLineY = winH < 360.0f ? 78.0f : 96.0f;
    float contentTop = headerLineY + 12.0f;

    ImVec2 cardMin(winPos.x + sidebarW + 10.0f, winPos.y + contentTop - 4.0f);
    ImVec2 cardMax(winPos.x + winW - 14.0f, winPos.y + winH - 14.0f);
    
    dl->AddRectFilled(cardMin, cardMax, IM_COL32(8, 5, 18, 248), 20.0f);
    
    float pulse = 0.55f + 0.45f * sinf(ImGui::GetTime() * 2.8f);
    dl->AddRect(ImVec2(cardMin.x - 2.0f, cardMin.y - 2.0f), ImVec2(cardMax.x + 2.0f, cardMax.y + 2.0f),
                IM_COL32(152, 82, 255, (int)(48 + 26 * pulse)), 22.0f, 0, 2.0f);

    dl->AddRect(cardMin, cardMax, IM_COL32(248, 198, 92, 165), 20.0f, 0, 1.6f);
    dl->AddRect(ImVec2(cardMin.x + 1.2f, cardMin.y + 1.2f), ImVec2(cardMax.x - 1.2f, cardMax.y - 1.2f),
                IM_COL32(152, 82, 255, 115), 19.0f, 0, 1.0f);

    static float anim_time = 0.0f;
    anim_time += 0.009f;

    const int num_points = 14;
    static ImVec2 points[num_points];
    static bool pts_init = false;

    if (!pts_init) {
        for (int i = 0; i < num_points; i++) {
            points[i] = ImVec2((float)(rand() % 100) / 100.0f, (float)(rand() % 100) / 100.0f);
        }
        pts_init = true;
    }

    ImVec2 actual_pts[num_points];
    for (int i = 0; i < num_points; i++) {
        float waveX = sinf(anim_time + i * 1.5f) * 0.05f;
        float waveY = cosf(anim_time * 0.8f + i * 2.0f) * 0.05f;
        actual_pts[i].x = bodyPos.x + (points[i].x + waveX) * bodySize.x;
        actual_pts[i].y = bodyPos.y + 75 + (points[i].y + waveY) * (bodySize.y - 75);
    }

    for (int i = 0; i < num_points; i++) {
        for (int j = i + 1; j < num_points; j++) {
            float dx = actual_pts[i].x - actual_pts[j].x;
            float dy = actual_pts[i].y - actual_pts[j].y;
            float dist = sqrtf(dx * dx + dy * dy);

            if (dist < (bodySize.x * 0.45f)) {
                int alpha = (int)(85 * (1.0f - dist / (bodySize.x * 0.45f)));
                dl->AddLine(actual_pts[i], actual_pts[j], IM_COL32(168, 102, 255, alpha), 1.2f);
            }
        }
        dl->AddCircleFilled(actual_pts[i], 2.0f, IM_COL32(248, 198, 92, 135), 8);
    }

    float titleX = sidebarW + (winW < 540.0f ? 20.0f : 30.0f);

    {
        float lx1 = winPos.x + sidebarW + 10.0f;
        float lx2 = winPos.x + winW - 10.0f;
        float ly  = winPos.y + headerLineY;
        dl->AddLine(ImVec2(lx1, ly), ImVec2(lx2, ly), IM_COL32(248, 198, 92, 130), 1.5f);
        dl->AddCircleFilled(ImVec2(lx1, ly), 4.0f, IM_COL32(248, 198, 92, 105), 16);
        dl->AddCircleFilled(ImVec2(lx2, ly), 4.0f, IM_COL32(168, 102, 255, 105), 16);
        for (int gi = 1; gi <= 3; gi++) {
            int a = (int)(30.0f / gi);
            dl->AddLine(ImVec2(lx1, ly + gi), ImVec2(lx2, ly + gi), IM_COL32(168, 102, 255, a), 1.0f);
        }
    }

    const char* rawTabTitles[] = { "ESP Settings", "Auto Play", "Auto Queue", "Extra Settings", "Info" };

    float titleY = winH < 360.0f ? 20.0f : 26.0f;
    SetCursorPos(ImVec2(titleX, titleY));
    SetWindowFontScale(winW < 540.0f ? 1.30f : 1.48f);
    {
        ImDrawList* dlTitle = GetWindowDrawList();
        ImVec2 titlePos = ImVec2(winPos.x + titleX, winPos.y + titleY);
        const char* currentTitle = TR(rawTabTitles[g_menu.currentTab]);
        dlTitle->AddText(ImVec2(titlePos.x + 1.5f, titlePos.y + 1.5f), IM_COL32(168, 102, 255, 70), currentTitle);
        dlTitle->AddText(titlePos, IM_COL32(252, 248, 255, 255), currentTitle);
        ImVec2 tsz = CalcTextSize(currentTitle);
        Dummy(ImVec2(tsz.x, tsz.y));
    }
    SetWindowFontScale(1.0f);

    contentTop = headerLineY + 12.0f;
    float padding = 20.0f;
    float contentW = winW - sidebarW - padding * 2.0f;
    float contentH = winH - contentTop - padding;

    SetCursorPos(ImVec2(sidebarW + padding, contentTop));

    PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    PushStyleVar(ImGuiStyleVar_ScrollbarSize, 8.0f);
    PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 20.0f);
    PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    PushStyleColor(ImGuiCol_ScrollbarGrab, IM_COL32(248, 198, 92, 185));
    PushStyleColor(ImGuiCol_ScrollbarGrabHovered, IM_COL32(255, 218, 130, 225));
    PushStyleColor(ImGuiCol_ScrollbarGrabActive, IM_COL32(248, 198, 92, 255));

    BeginChild(O("##ContentArea"), ImVec2(contentW, contentH), false, ImGuiWindowFlags_None);

    {
        ImGuiIO& io = GetIO();
        static bool isScrolling = false;
        static bool isSlidingH = false;

        if (IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem)) {
            if (io.MouseDown[0]) {
                if (!isScrolling && !isSlidingH) {
                    float dx = fabsf(io.MousePos.x - io.MouseClickedPos[0].x);
                    float dy = fabsf(io.MousePos.y - io.MouseClickedPos[0].y);
                    if (dx * dx + dy * dy > 64.0f) {
                        if (dy > dx) { isScrolling = true; }
                        else { isSlidingH = true; }
                    }
                }
                if (isScrolling && fabsf(io.MouseDelta.y) > 0.0f) {
                    SetScrollY(GetScrollY() - io.MouseDelta.y);
                }
            } else {
                isScrolling = false;
                isSlidingH = false;
            }
        } else if (!io.MouseDown[0]) {
            isScrolling = false;
            isSlidingH = false;
        }
    }

    switch (g_menu.currentTab) {
        case 0: {
            Dummy(ImVec2(0, 6));
            DrawSectionHeader(TR("ESP"));
            need_save |= ToggleSwitch(TR("Draw Prediction Lines"), &persistent_bool[O("bESP_DrawPredictionLine")]);
            Dummy(ImVec2(0, 4));
            need_save |= ToggleSwitch(TR("Draw Pockets"), &persistent_bool[O("bESP_DrawPockets")]);
            Dummy(ImVec2(0, 4));
            need_save |= ToggleSwitch(TR("Show Ball Numbers"), &persistent_bool[O("bESP_ShowBallNumbers")]);
            Dummy(ImVec2(0, 4));
            need_save |= ToggleSwitch(TR("Bounce Sync"), &persistent_bool[O("bESP_BounceMarkers")]);
            Dummy(ImVec2(0, 10));

            DrawSectionHeader(TR("Line Style"));
            std::vector<std::string> lineStyles = { TR("Solid"), TR("Stripe"), TR("Colors") };
            if (!persistent_int.count(O("iLineStyle"))) persistent_int[O("iLineStyle")] = 0;
            need_save |= GlassSegmentedControl(TR("Line Style"), &persistent_int[O("iLineStyle")], lineStyles);

            if (persistent_int[O("iLineStyle")] == 2) {
                Dummy(ImVec2(0, 6));
                std::vector<std::string> colorModes = { TR("Default"), TR("Vivid"), TR("Chroma") };
                if (!persistent_int.count(O("iColorMode"))) persistent_int[O("iColorMode")] = 0;
                need_save |= GlassSegmentedControl(TR("Color Mode"), &persistent_int[O("iColorMode")], colorModes);
            }

            Dummy(ImVec2(0, 10));
            DrawSectionHeader(TR("ESP Settings"));
            if (!persistent_int.count(O("iLineThickness"))) persistent_int[O("iLineThickness")] = 9;
            need_save |= CustomSliderInt(TR("Line Thickness"), &persistent_int[O("iLineThickness")], 1, 15);
            Dummy(ImVec2(0, 4));
            need_save |= CustomSliderFloat(TR("Line Transparency"), &persistent_float[O("fESP_LineAlpha")], 0.1f, 1.0f);
            Dummy(ImVec2(0, 4));
            need_save |= CustomSliderFloat(TR("Pocket Size"), &persistent_float[O("fESP_PocketSize")], 10.0f, 100.0f);
            Dummy(ImVec2(0, 4));
            need_save |= CustomSliderFloat(TR("Ball Predicted Size"), &persistent_float[O("fESP_BallSize")], 5.0f, 40.0f);
            Dummy(ImVec2(0, 4));
            need_save |= CustomSliderFloat(TR("Start Point Size"), &persistent_float[O("fESP_StartPointSize")], 2.0f, 40.0f);
            Dummy(ImVec2(0, 12));

            {
                ImVec2 p = GetCursorScreenPos();
                ImVec2 btnSz = ImVec2(GetContentRegionAvail().x, 75.0f);
                ImGuiID id = GetID(O("##SaveConfigBtn"));
                bool h, hld;
                if (ButtonBehavior(ImRect(p, p + btnSz), id, &h, &hld)) {
                    svConfig_Save();
                    save_persistence();
                }
                DrawLiquidGlass(dl, p, p + btnSz, 16.0f, h ? 1.2f : 1.0f, true);
                ImVec2 tsz = CalcTextSize(TR("SAVE CHANGES"));
                dl->AddText(ImVec2(p.x + (btnSz.x - tsz.x)*0.5f, p.y + (btnSz.y - tsz.y)*0.5f), Theme::CyanAccent, TR("SAVE CHANGES"));
                Dummy(btnSz);
            }
            break;
        }
        case 1: {
            Dummy(ImVec2(0, 6));
            DrawSectionHeader(TR("Auto Play"));
            if (!persistent_bool.count(O("bEnableAuto"))) persistent_bool[O("bEnableAuto")] = false;
            if (!persistent_int.count(O("iAutoModeChoice"))) persistent_int[O("iAutoModeChoice")] = 0;

            if (ToggleSwitch(TR("Enable Auto"), &persistent_bool[O("bEnableAuto")])) {
                if (!persistent_bool[O("bEnableAuto")]) {
                    persistent_bool[O("bAutoPlaySwitch")] = false;
                    persistent_bool[O("bAutoAimSwitch")] = false;
                    AutoPlay::bAutoPlaySwitch = false;
                    AutoPlay::bAutoAimSwitch = false;
                } else {
                    if (persistent_int[O("iAutoModeChoice")] == 0) {
                        persistent_bool[O("bAutoPlaySwitch")] = true;
                        persistent_bool[O("bAutoAimSwitch")] = false;
                    } else {
                        persistent_bool[O("bAutoPlaySwitch")] = false;
                        persistent_bool[O("bAutoAimSwitch")] = true;
                    }
                    AutoPlay::bAutoPlaySwitch = persistent_bool[O("bAutoPlaySwitch")];
                    AutoPlay::bAutoAimSwitch = persistent_bool[O("bAutoAimSwitch")];
                }
                AutoPlay::bAutoPlaying = false;
                AutoPlay::currentMode = AutoPlay::MODE_OFF;
                AutoPlay::ClearState();
                need_save = true;
            }

            if (persistent_bool[O("bEnableAuto")]) {
                Dummy(ImVec2(0, 4));
                std::vector<std::string> autoModes = { TR("Auto Play"), TR("Auto Aim") };
                if (GlassSegmentedControl(TR("Auto Mode"), &persistent_int[O("iAutoModeChoice")], autoModes)) {
                    if (persistent_int[O("iAutoModeChoice")] == 0) {
                        persistent_bool[O("bAutoPlaySwitch")] = true;
                        persistent_bool[O("bAutoAimSwitch")] = false;
                    } else {
                        persistent_bool[O("bAutoPlaySwitch")] = false;
                        persistent_bool[O("bAutoAimSwitch")] = true;
                    }
                    AutoPlay::bAutoPlaySwitch = persistent_bool[O("bAutoPlaySwitch")];
                    AutoPlay::bAutoAimSwitch = persistent_bool[O("bAutoAimSwitch")];
                    AutoPlay::bAutoPlaying = false;
                    AutoPlay::currentMode = AutoPlay::MODE_OFF;
                    AutoPlay::ClearState();
                    need_save = true;
                }
            }

            Dummy(ImVec2(0, 10));
            DrawSectionHeader(TR("Play Style"));
            std::vector<std::string> styles = { TR("Human Play"), TR("Wild Play") };
            if (!persistent_int.count(O("iPlayStyle"))) persistent_int[O("iPlayStyle")] = 0;
            need_save |= GlassSegmentedControl(TR("Play Style"), &persistent_int[O("iPlayStyle")], styles);
            AutoPlay::playStyle = (AutoPlay::PlayStyle)persistent_int[O("iPlayStyle")];

            Dummy(ImVec2(0, 6));
            std::vector<std::string> nineModes = { TR("Best Shot"), TR("Snipe 9") };
            if (!persistent_int.count(O("iNineMode"))) persistent_int[O("iNineMode")] = 1;
            need_save |= GlassSegmentedControl(TR("9-Ball Strategy"), &persistent_int[O("iNineMode")], nineModes);
            AutoPlay::nineBallStrategy = (AutoPlay::NineBallStrategy)(persistent_int[O("iNineMode")] + 1);

            Dummy(ImVec2(0, 10));
            DrawSectionHeader(TR("Auto Call Pocket"));
            if (!persistent_bool.count(O("bAutoPocket"))) persistent_bool[O("bAutoPocket")] = true;
            need_save |= ToggleSwitch(TR("Auto Call Pocket"), &persistent_bool[O("bAutoPocket")]);
            AutoPlay::bAutoPocket = persistent_bool[O("bAutoPocket")];

            Dummy(ImVec2(0, 4));
            if (!persistent_bool.count(O("bPocketTargetVisual"))) persistent_bool[O("bPocketTargetVisual")] = true;
            need_save |= ToggleSwitch(TR("Show Pocket Target Visual"), &persistent_bool[O("bPocketTargetVisual")]);

            Dummy(ImVec2(0, 6));
            std::vector<std::string> powerSides = { TR("Left Side"), TR("Right Side") };
            if (!persistent_int.count(O("iPowerBarSide"))) persistent_int[O("iPowerBarSide")] = 0;
            need_save |= GlassSegmentedControl(TR("Power Bar Side"), &persistent_int[O("iPowerBarSide")], powerSides);
            break;
        }
        case 2: {
            Dummy(ImVec2(0, 6));
            DrawSectionHeader(TR("Auto Queue"));
            need_save |= ToggleSwitch(TR("Enable Auto Queue"), &persistent_bool[O("bAutoQueue")]);
            Dummy(ImVec2(0, 8));

            std::vector<std::string> qModes = { TR("Last Selected"), TR("Smart"), TR("Fix Table") };
            need_save |= GlassSegmentedControl(TR("Mode"), &persistent_int[O("iAutoQueue_Mode")], qModes);

            if (persistent_int[O("iAutoQueue_Mode")] == 1) {
                Dummy(ImVec2(0, 8));
                DrawSectionHeader(TR("Bet Percent"));
                need_save |= CustomSliderInt(TR("Bet Percent"), &persistent_int[O("iAutoQueue_BetPercent")], 1, 100);
            }

            if (persistent_int[O("iAutoQueue_Mode")] == 2) {
                Dummy(ImVec2(0, 8));
                DrawSectionHeader(TR("Select Table"));
                Dummy(ImVec2(0, 4));

                static const char* tableLabels[] = {
                    "100", "200", "1k", "2.5k", "10k", "50k", "100k", "500k",
                    "1M", "2M", "5M", "8M", "10M", "20M", "30M", "50M", "200M"
                };

                int& selected = persistent_int[O("iAutoQueue_FixTable")];
                float avail = GetContentRegionAvail().x;
                int cols = 3;
                float gap = 8.0f;
                float btnW = (avail - gap * (cols - 1)) / cols;
                float btnH = 65.0f;

                for (int i = 0; i < 17; i++) {
                    if (i % cols != 0) SameLine(0, gap);

                    ImVec2 p = GetCursorScreenPos();
                    ImVec2 size(btnW, btnH);
                    char btnId[64];
                    snprintf(btnId, sizeof(btnId), "%s##tbl_%d", tableLabels[i], i);

                    SetCursorScreenPos(p);
                    bool pressed = InvisibleButton(btnId, size);
                    bool h = IsItemHovered();
                    bool isSel = (selected == i);

                    DrawLiquidGlass(dl, p, p + size, 12.0f, h ? 1.15f : 1.0f, isSel);
                    ImVec2 ts = CalcTextSize(tableLabels[i]);
                    dl->AddText(ImVec2(p.x + (btnW - ts.x) * 0.5f, p.y + (btnH - ts.y) * 0.5f),
                                isSel ? Theme::CyanAccent : Theme::TextMuted, tableLabels[i]);

                    if (pressed) {
                        selected = i;
                        need_save = true;
                    }
                }
            }
            break;
        }
        case 3: {
            Dummy(ImVec2(0, 6));
            DrawSectionHeader(TR("Language"));
            std::vector<std::string> languages = { TR("English"), TR("Arabic") };
            if (!persistent_int.count(O("iLanguage"))) persistent_int[O("iLanguage")] = 0;
            need_save |= GlassSegmentedControl(TR("Language"), &persistent_int[O("iLanguage")], languages);

            Dummy(ImVec2(0, 10));
            DrawSectionHeader(TR("Extra Settings"));
            if (!persistent_bool.count(O("bDisableAds"))) persistent_bool[O("bDisableAds")] = true;
            need_save |= ToggleSwitch(TR("Disable Ads"), &persistent_bool[O("bDisableAds")]);
            Dummy(ImVec2(0, 4));
            need_save |= ToggleSwitch(TR("Hide Resolution Text"), &persistent_bool[O("bHideResText")]);
            Dummy(ImVec2(0, 4));
            need_save |= ToggleSwitch(TR("FPS Counter"), &persistent_bool[O("bFpsCounter")]);
            Dummy(ImVec2(0, 10));

            DrawSectionHeader(TR("Prediction FPS"));
            if (!persistent_float.count(O("fScannerLevel"))) persistent_float[O("fScannerLevel")] = 50.0f;
            need_save |= CustomSliderFloat(TR("Scanner Level"), &persistent_float[O("fScannerLevel")], 0.0f, 100.0f, "%.0f%%");
            Dummy(ImVec2(0, 4));

            if (!persistent_float.count(O("fPredictionFps"))) persistent_float[O("fPredictionFps")] = 30.0f;
            need_save |= CustomSliderFloat(TR("Prediction FPS"), &persistent_float[O("fPredictionFps")], 15.0f, 30.0f, "%.0f FPS");
            Dummy(ImVec2(0, 4));

            need_save |= ToggleSwitch(TR("Prediction After Shot"), &persistent_bool[O("bPredictionAfterShot")]);
            Dummy(ImVec2(0, 4));
            need_save |= ToggleSwitch(TR("Disable Flicker"), &persistent_bool[O("bDisableFlicker")]);
            break;
        }
        case 4: {
            Dummy(ImVec2(0, 6));
            DrawSectionHeader(TR("Device"));
            static char s_manufacturer[PROP_VALUE_MAX] = {};
            static char s_model[PROP_VALUE_MAX]        = {};
            static char s_android_ver[PROP_VALUE_MAX]  = {};
            static bool s_props_loaded = false;
            if (!s_props_loaded) {
                __system_property_get("ro.product.manufacturer", s_manufacturer);
                __system_property_get("ro.product.model",        s_model);
                __system_property_get("ro.build.version.release", s_android_ver);
                s_props_loaded = true;
            }

            InfoRow(TR("Device"), (s_manufacturer[0] != '\0') ? s_manufacturer : TR("Unknown"));
            Dummy(ImVec2(0, 6));
            InfoRow(TR("Model"), (s_model[0] != '\0') ? s_model : TR("Unknown"));
            Dummy(ImVec2(0, 6));
            {
                static char verBuf[PROP_VALUE_MAX + 10] = {};
                static bool verBufInit = false;
                if (!verBufInit) {
                    snprintf(verBuf, sizeof(verBuf), "Android %s",
                             (s_android_ver[0] != '\0') ? s_android_ver : "?");
                    verBufInit = true;
                }
                InfoRow(O("Firmware"), verBuf);
            }

            Dummy(ImVec2(0, 12));
            DrawSectionHeader(TR("Status"));
            InfoRow(TR("Status"), TR("Activated"), true);
            Dummy(ImVec2(0, 6));
            {
                const char* keyDisplay = (g_Key.empty() || g_Key == "N/A") ? O("Active") : g_Key.c_str();
                InfoRow(O("Activation Code"), keyDisplay, false);
            }

            Dummy(ImVec2(0, 12));
            DrawSectionHeader(TR("Version"));
            InfoRow(O("Developer"), O("@lQ_M7"), true);
            Dummy(ImVec2(0, 6));
            InfoRow(O("Version"), O("M7 PRO Royal Edition"), true);
            break;
        }
    }

    if (need_save) save_persistence();
    EndChild();
    PopStyleColor(5);
    PopStyleVar(2);

    DrawResizeHandle(dl, winPos, winW, winH);
}

struct ToastMsg {
    std::string text;
    float alpha;
    float targetY;
    float currentY;
    double spawnTime;
};
static std::vector<ToastMsg> g_Toasts;
static double g_lastToastTime = 0.0;
static int g_toastState = 0;

static void PushToast(const std::string& text) {
    for (auto& t : g_Toasts) {
        t.targetY -= 85.0f;
    }
    ToastMsg t;
    t.text = text;
    t.alpha = 0.0f;
    t.targetY = ImGui::GetIO().DisplaySize.y - 140.0f;
    t.currentY = t.targetY + 40.0f;
    t.spawnTime = ImGui::GetTime();
    g_Toasts.push_back(t);
    g_lastToastTime = ImGui::GetTime();
}

static void DrawToasts(ImDrawList* draw) {
    if (!persistent_bool[O("bDisableFlicker")]) {
        if (!g_Toasts.empty()) { g_Toasts.clear(); g_toastState = 0; }
        return;
    }

    double now = ImGui::GetTime();
    bool isScanning = (AutoPlay::currentMode != AutoPlay::MODE_OFF && AutoPlay::state == AutoPlay::SCANNING);
    bool isFound = (AutoPlay::g_CurrentCandidate.idx != -1);

    if (isFound) {
        if (g_toastState != 2) {
            PushToast(O("Shot Found!"));
            g_toastState = 2;
        } else if (now - g_lastToastTime > 1.5) {
            g_Toasts.clear();
        }
    } else if (isScanning) {
        if (g_toastState != 1 || now - g_lastToastTime > 1.2) {
            if (g_toastState != 1) {
                PushToast(O("Scanning..."));
            } else {
                int r = rand() % 2;
                PushToast(r == 0 ? O("Scanning...") : O("Finding Shot..."));
            }
            g_toastState = 1;
        }
    } else {
        if (g_toastState == 1) {
            g_Toasts.clear();
            g_toastState = 0;
        }
    }

    float dt = ImGui::GetIO().DeltaTime;
    for (int i = 0; i < (int)g_Toasts.size(); i++) {
        auto& t = g_Toasts[i];
        bool isLatest = (i == (int)g_Toasts.size() - 1);
        if (!isLatest || (now - t.spawnTime > 1.5 && g_toastState != 2)) {
            t.alpha -= dt * 2.5f;
        } else {
            t.alpha += dt * 4.0f;
        }
        if (t.alpha > 1.0f) t.alpha = 1.0f;
        t.currentY += (t.targetY - t.currentY) * 6.0f * dt;

        if (t.alpha <= 0.01f) {
            g_Toasts.erase(g_Toasts.begin() + i);
            i--;
            continue;
        }

        ImFont* font = ImGui::GetFont();
        float fontSize = font->FontSize * 1.2f;
        ImVec2 textSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, t.text.c_str());

        float paddingX = 36.0f;
        float paddingY = 22.0f;
        float boxW = textSize.x + paddingX * 2.0f;
        float boxH = textSize.y + paddingY * 2.0f;

        float x = ImGui::GetIO().DisplaySize.x - boxW - 30.0f;
        float y = t.currentY;

        ImU32 bgCol = IM_COL32(16, 10, 34, (int)(t.alpha * 235));
        ImU32 textCol = IM_COL32(252, 248, 255, (int)(t.alpha * 255));

        draw->AddRectFilled(ImVec2(x, y), ImVec2(x + boxW, y + boxH), bgCol, 10.0f);
        draw->AddRect(ImVec2(x, y), ImVec2(x + boxW, y + boxH), IM_COL32(248, 198, 92, (int)(t.alpha * 210)), 10.0f, 0, 1.8f);
        draw->AddText(font, fontSize, ImVec2(x + paddingX, y + paddingY), textCol, t.text.c_str(), NULL, 0.0f, NULL);
    }
}

INLINE void DrawMenu(ImGuiIO& io) {
    if (IsLoggedIn()) {
        if (is_segv_handler_active()) {
            jump_buffer_active = 1;
            if (!sigsetjmp(jump_buffer, 1)) {
                ImDrawList* bgDraw = GetBackgroundDrawList();
                DrawESP(bgDraw);
                DrawToasts(bgDraw);

                bool showRes = !persistent_bool[O("bHideResText")];
                bool showFps = persistent_bool[O("bFpsCounter")];

                float currentY = 8.0f;
                float boxWidth = 140.0f;
                float boxHeight = 26.0f;
                float padY = 5.0f;

                ImFont* font = ImGui::GetFont();
                float fontSz = font->FontSize * 0.88f;

                if (showRes) {
                    char resBuf[64];
                    snprintf(resBuf, sizeof(resBuf), "%d x %d", Width, Height);
                    ImVec2 resSz = font->CalcTextSizeA(fontSz, FLT_MAX, 0.0f, resBuf);
                    
                    float calcW = ImMax(boxWidth, resSz.x + 20.0f);
                    float boxX1 = Width * 0.5f - calcW * 0.5f;
                    float boxY1 = currentY;
                    float boxX2 = boxX1 + calcW;
                    float boxY2 = boxY1 + boxHeight;

                    bgDraw->AddRectFilled(ImVec2(boxX1, boxY1), ImVec2(boxX2, boxY2), IM_COL32(16, 10, 34, 200), 7.0f);
                    bgDraw->AddRect(ImVec2(boxX1, boxY1), ImVec2(boxX2, boxY2), IM_COL32(248, 198, 92, 130), 7.0f, 0, 1.0f);
                    bgDraw->AddText(font, fontSz, ImVec2(boxX1 + (calcW - resSz.x) * 0.5f, boxY1 + (boxHeight - resSz.y) * 0.5f), IM_COL32(248, 198, 92, 230), resBuf);

                    currentY = boxY2 + padY;
                }

                if (showFps) {
                    float fps = ImGui::GetIO().Framerate;
                    char fpsBuf[32];
                    snprintf(fpsBuf, sizeof(fpsBuf), "%.0f FPS", fps);
                    ImVec2 fpsSz = font->CalcTextSizeA(fontSz, FLT_MAX, 0.0f, fpsBuf);

                    float calcW = ImMax(boxWidth, fpsSz.x + 20.0f);
                    float boxX1 = Width * 0.5f - calcW * 0.5f;
                    float boxY1 = currentY;
                    float boxX2 = boxX1 + calcW;
                    float boxY2 = boxY1 + boxHeight;

                    ImU32 fpsCol = fps >= 55.0f ? IM_COL32(52, 218, 172, 235)
                                 : fps >= 30.0f ? IM_COL32(248, 198, 92, 235)
                                               : IM_COL32(255, 82, 118, 235);

                    bgDraw->AddRectFilled(ImVec2(boxX1, boxY1), ImVec2(boxX2, boxY2), IM_COL32(16, 10, 34, 200), 7.0f);
                    bgDraw->AddRect(ImVec2(boxX1, boxY1), ImVec2(boxX2, boxY2), fpsCol, 7.0f, 0, 1.0f);
                    bgDraw->AddText(font, fontSz, ImVec2(boxX1 + (calcW - fpsSz.x) * 0.5f, boxY1 + (boxHeight - fpsSz.y) * 0.5f), fpsCol, fpsBuf);
                }

            }
            jump_buffer_active = 0;
        }

        if (g_menu.isOpen) {
            g_menu.menuAlpha += (1.0f - g_menu.menuAlpha) * io.DeltaTime * 12.0f;
        } else {
            g_menu.menuAlpha = 0.0f;
            g_menu.showPanelSettings = false;
        }

        if (g_menu.menuAlpha > 0.01f) {
            float maxW = ImMax(420.0f, (float)Width - 28.0f);
            float maxH = ImMax(300.0f, (float)Height - 28.0f);
            if (!g_menu.panelSizeInitialized) {
                g_menu.panelWidth  = ImClamp((float)Width  * 0.88f, 420.0f, 1440.0f);
                g_menu.panelHeight = ImClamp((float)Height * 0.82f, 300.0f, 920.0f);
                g_menu.panelSizeInitialized = true;
            }
            g_menu.panelWidth = ImClamp(g_menu.panelWidth, 420.0f, maxW);
            g_menu.panelHeight = ImClamp(g_menu.panelHeight, 300.0f, maxH);
            float winW = g_menu.panelWidth;
            float winH = g_menu.panelHeight;
            float sidebarW = ImClamp(winW * 0.38f, 180.0f, 320.0f);
            g_menu.sidebarWidth = sidebarW;

            SetNextWindowSize(ImVec2(winW, winH), g_menu.resizing ? ImGuiCond_Always : ImGuiCond_FirstUseEver);
            SetNextWindowPos(ImVec2(Width / 2.0f, Height / 2.0f), ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));

            float a = g_menu.menuAlpha * g_menu.menuOpacity;
            PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.066f, 0.042f, 0.145f, a * 0.88f));
            PushStyleVar(ImGuiStyleVar_WindowRounding, 32.0f);
            PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
            PushStyleVar(ImGuiStyleVar_Alpha, g_menu.menuAlpha);

            ImGuiWindowFlags winFlags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoMove;

            if (Begin(O("##MainMenu"), &g_menu.isOpen, winFlags)) {
                ImDrawList* dl = GetWindowDrawList();
                ImVec2 wp = GetWindowPos();
                ImVec2 ws = GetWindowSize();
                g_menu.panelWidth = ImClamp(ws.x, 420.0f, maxW);
                g_menu.panelHeight = ImClamp(ws.y, 300.0f, maxH);
                winW = g_menu.panelWidth;
                winH = g_menu.panelHeight;
                sidebarW = ImClamp(winW * 0.38f, 180.0f, 320.0f);
                g_menu.sidebarWidth = sidebarW;

                DrawGlassFrameBorder(dl, wp, ImVec2(wp.x + ws.x, wp.y + ws.y), 32.0f, g_menu.menuAlpha);

                DrawSidebar(sidebarW, winH);
                DrawContentArea(sidebarW, winW, winH);
            }
            End();

            PopStyleVar(4);
            PopStyleColor();
        }
    }
}

static void DrawSword(ImDrawList* dl, ImVec2 center, float len, float angle, ImU32 col, float alpha) {
    float cx = cosf(angle), cy = sinf(angle);
    float px = -cy, py = cx;

    float bw   = len * 0.09f;
    float tipL = len * 0.62f;
    float hiltL= len * 0.26f;
    float guardW = len * 0.30f;
    float guardT = len * 0.05f;

    ImVec2 tipPt  (center.x + cx*tipL,  center.y + cy*tipL);
    ImVec2 base1  (center.x + px*bw,    center.y + py*bw);
    ImVec2 base2  (center.x - px*bw,    center.y - py*bw);
    dl->AddTriangleFilled(tipPt, base1, base2, col);
    ImVec2 g1(center.x + px*guardW - cx*guardT, center.y + py*guardW - cy*guardT);
    ImVec2 g2(center.x - px*guardW - cx*guardT, center.y - py*guardW - cy*guardT);
    ImVec2 g3(center.x - px*guardW + cx*guardT, center.y - py*guardW + cy*guardT);
    ImVec2 g4(center.x + px*guardW + cx*guardT, center.y + py*guardW + cy*guardT);
    dl->AddQuadFilled(g1, g2, g3, g4, col);
    ImVec2 h1(center.x + px*(bw*0.55f) - cx*hiltL, center.y + py*(bw*0.55f) - cy*hiltL);
    ImVec2 h2(center.x - px*(bw*0.55f) - cx*hiltL, center.y - py*(bw*0.55f) - cy*hiltL);
    dl->AddQuadFilled(base2, base1, h1, h2, col);
    ImVec2 pommel(center.x - cx*hiltL, center.y - cy*hiltL);
    dl->AddCircleFilled(pommel, len * 0.07f, col, 14);
    (void)alpha;
}

static ImVec2 g_floatBtnCenter = ImVec2(-999.0f, -999.0f);
static float  g_floatBtnRadius = 50.0f;

static void DrawToggleButton(bool cancelMode) {
    if (!cancelMode && !AutoPlay::bAutoPlaySwitch && !AutoPlay::bAutoAimSwitch) {
        AutoPlay::bAutoPlaying = false;
        AutoPlay::currentMode = AutoPlay::MODE_OFF;
        return;
    }
    if (g_floatBtnCenter.x < 0.0f) return;

    float r     = g_floatBtnRadius;
    float winSz = r * 2.0f + 16.0f;

    float posX = g_floatBtnCenter.x - winSz * 0.5f;
    float posY = g_floatBtnCenter.y + g_floatBtnRadius + 18.0f;

    SetNextWindowSize(ImVec2(winSz, winSz), ImGuiCond_Always);
    SetNextWindowPos(ImVec2(posX, posY), ImGuiCond_Always);
    PushStyleColor(ImGuiCol_WindowBg, IM_COL32(0, 0, 0, 0));
    PushStyleColor(ImGuiCol_Border,   IM_COL32(0, 0, 0, 0));
    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));

    if (Begin(O("##ToggleBtn"), nullptr,
              ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
              ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) {

        ImVec2 center(posX + winSz * 0.5f, posY + winSz * 0.5f);
        ImDrawList* dl = GetWindowDrawList();
        float t = ImGui::GetTime();

        SetCursorPos(ImVec2(0, 0));
        bool clicked = InvisibleButton(O("##TglBtnHit"), ImVec2(winSz, winSz));

        static float spinAnim    = 0.0f;
        static bool  prevPlaying = false;
        static float glowAnim    = 0.0f;

        bool stateChanged = (AutoPlay::bAutoPlaying != prevPlaying);
        prevPlaying = AutoPlay::bAutoPlaying;
        if (stateChanged) spinAnim = 1.0f;
        if (spinAnim > 0.0f) spinAnim -= ImGui::GetIO().DeltaTime * 2.2f;
        spinAnim = ImClamp(spinAnim, 0.0f, 1.0f);

        float spinAngle = sinf(spinAnim * IM_PI) * IM_PI;

        float targetGlow = AutoPlay::bAutoPlaying ? 1.0f : 0.0f;
        glowAnim += (targetGlow - glowAnim) * ImGui::GetIO().DeltaTime * 6.0f;
        float glow = 0.5f + 0.5f * sinf(t * 3.8f);

        dl->AddCircleFilled(center, r + 2.0f, IM_COL32(0, 0, 0, 110), 64);
        dl->AddCircleFilled(center, r,         IM_COL32(18, 10, 42, 232), 64);
        float ringAlpha = (int)(180 + 60 * glow * glowAnim);
        ImU32 ringCol = AutoPlay::bAutoPlaying
            ? IM_COL32(255, 76,  112, (int)ringAlpha)
            : IM_COL32(248, 198, 92,  (int)(185 + 50*glowAnim));
        dl->AddCircle(center, r,         ringCol, 64, 2.5f);
        dl->AddCircle(center, r - 3.5f,  IM_COL32(185, 130, 255, 36), 64, 1.0f);
        dl->AddCircleFilled(ImVec2(center.x - r*0.30f, center.y - r*0.34f),
                            r * 0.24f, IM_COL32(255, 240, 200, 22), 18);

        if (glowAnim > 0.02f) {
            float gr = r + 6.0f + glow * 7.0f * glowAnim;
            int   ga = (int)(105 * glowAnim * (1.0f - glow * 0.4f));
            ImU32 glowCol = AutoPlay::bAutoPlaying
                ? IM_COL32(255, 76, 112, ga)
                : IM_COL32(248, 198, 92, ga);
            dl->AddCircle(center, gr, glowCol, 64, 4.0f);
        }

        float sLen    = r * 0.95f;
        float baseRot = IM_PI * 0.25f;

        ImU32 swordCol;
        if (AutoPlay::bAutoPlaying) {
            int sa = (int)(210 + 45 * glow);
            swordCol = IM_COL32(255, 86, 122, sa);
        } else {
            swordCol = IM_COL32(248, 202, 102, 240);
        }
        DrawSword(dl, center, sLen,  baseRot + spinAngle, swordCol, 1.0f);
        DrawSword(dl, center, sLen, -baseRot + IM_PI + spinAngle, swordCol, 1.0f);

        if (AutoPlay::bAutoPlaying) {
            float xs = r * 0.18f;
            int xa = (int)(230 + 25 * glow);
            dl->AddLine(ImVec2(center.x-xs, center.y-xs), ImVec2(center.x+xs, center.y+xs),
                        IM_COL32(255,255,255, xa), 3.0f);
            dl->AddLine(ImVec2(center.x+xs, center.y-xs), ImVec2(center.x-xs, center.y+xs),
                        IM_COL32(255,255,255, xa), 3.0f);
        }

        if (clicked) {
            if (cancelMode) {
                persistent_bool[O("bAutoQueue")] = false;
            } else {
                AutoPlay::bAutoPlaying = !AutoPlay::bAutoPlaying;
                if (AutoPlay::bAutoPlaying) {
                    if (AutoPlay::bAutoPlaySwitch) AutoPlay::currentMode = AutoPlay::MODE_AUTO_PLAY;
                    else if (AutoPlay::bAutoAimSwitch) AutoPlay::currentMode = AutoPlay::MODE_AUTO_AIM;
                    AutoPlay::ClearState();
                } else {
                    AutoPlay::currentMode = AutoPlay::MODE_OFF;
                }
            }
        }
    }
    End();
    PopStyleVar();
    PopStyleColor(2);
}

static void DrawAnimatedFire(ImDrawList* dl, ImVec2 center, float radius, float time) {
    float pulse = 0.55f + 0.45f * sinf(time * 3.5f);
    dl->AddCircle(center, radius + 12.0f + pulse * 6.0f, IM_COL32(142, 68, 255, (int)(52 + 32 * pulse)), 48, 4.0f);
    dl->AddCircle(center, radius + 4.0f, IM_COL32(248, 198, 92, (int)(120 + 42 * pulse)), 48, 2.0f);

    const int flameCount = 42;
    for (int i = 0; i < flameCount; i++) {
        float norm = (float)i / (float)flameCount;
        float angle = norm * IM_PI * 2.0f - IM_PI * 0.5f;

        float topFactor = 0.5f + 0.5f * cosf(angle + IM_PI * 0.5f);
        topFactor = powf(topFactor, 1.4f);

        float wave1 = sinf(time * 7.0f + i * 0.45f);
        float wave2 = cosf(time * 11.0f + i * 0.85f);
        float flick = 0.65f + 0.35f * wave1 * wave2;

        float baseLen = radius * (0.35f + 0.90f * topFactor);
        float flameH  = baseLen * (0.80f + 0.50f * flick);

        float bx = center.x + cosf(angle) * (radius * 0.94f);
        float by = center.y + sinf(angle) * (radius * 0.94f);

        float tipX = bx + cosf(angle) * flameH + wave1 * 5.0f * (1.0f + topFactor);
        float tipY = by + sinf(angle) * flameH - (flameH * 0.45f * topFactor) + wave2 * 4.0f;

        float halfW = (radius * 0.12f) * (0.6f + 0.6f * topFactor) * (0.8f + 0.2f * flick);
        float perpX = -sinf(angle);
        float perpY =  cosf(angle);

        ImVec2 pLeft (bx - perpX * halfW, by - perpY * halfW);
        ImVec2 pRight(bx + perpX * halfW, by + perpY * halfW);
        ImVec2 pTip  (tipX, tipY);

        dl->AddTriangleFilled(pLeft, pRight, pTip, IM_COL32(118, 46, 225, (int)(185 * flick)));

        ImVec2 pInnerTip(bx + (tipX - bx) * 0.68f, by + (tipY - by) * 0.68f);
        dl->AddTriangleFilled(
            ImVec2(bx - perpX * halfW * 0.6f, by - perpY * halfW * 0.6f),
            ImVec2(bx + perpX * halfW * 0.6f, by + perpY * halfW * 0.6f),
            pInnerTip, IM_COL32(248, 192, 78, (int)(225 * flick)));

        if (topFactor > 0.35f) {
            ImVec2 pCoreTip(bx + (tipX - bx) * 0.40f, by + (tipY - by) * 0.40f);
            dl->AddTriangleFilled(
                ImVec2(bx - perpX * halfW * 0.3f, by - perpY * halfW * 0.3f),
                ImVec2(bx + perpX * halfW * 0.3f, by + perpY * halfW * 0.3f),
                pCoreTip, IM_COL32(255, 248, 225, (int)(242 * flick)));
        }
    }

    for (int i = 0; i < 18; i++) {
        float life = fmodf(time * 1.8f + i * 0.13f, 1.0f);
        float ang  = -IM_PI * 0.5f + (sinf(i * 3.7f) * IM_PI * 0.35f);
        float dist = radius * 0.9f + life * radius * 1.5f;

        ImVec2 sparkPos(
            center.x + cosf(ang) * dist + sinf(time * 4.0f + i) * 8.0f,
            center.y + sinf(ang) * dist - life * radius * 0.8f
        );

        int sparkAlpha = (int)((1.0f - life) * (1.0f - life) * 255);
        dl->AddCircleFilled(sparkPos, 1.5f + (1.0f - life) * 2.0f, IM_COL32(255, 228, 155, sparkAlpha), 8);
    }
}

static void DrawFloatingButton(ImGuiIO& io) {
    static ImVec2 buttonPos = ImVec2(80, 160);
    static bool isDragging = false;
    static float hoverAnim = 0.0f;

    float buttonRadius = 72.0f;
    float firePaddingSides  = 60.0f;
    float firePaddingTop    = 130.0f;
    float firePaddingBottom = 50.0f;
    float buttonSize   = buttonRadius * 2.0f;
    float totalWidth   = buttonSize + firePaddingSides * 2.0f;
    float totalHeight  = buttonSize + firePaddingTop + firePaddingBottom;

    SetNextWindowPos(buttonPos, ImGuiCond_Always);
    SetNextWindowSize(ImVec2(totalWidth + 10.0f, totalHeight + 10.0f), ImGuiCond_Always);
    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

    if (Begin(O("##FloatBtnNeonWolf"), nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings)) {
        ImDrawList* dl = GetWindowDrawList();
        ImVec2 center = ImVec2(buttonPos.x + firePaddingSides + buttonRadius, buttonPos.y + firePaddingTop + buttonRadius);
        g_floatBtnCenter = center;
        g_floatBtnRadius = buttonRadius;

        SetCursorPos(ImVec2(0, 0));
        InvisibleButton(O("##FloatBtnHitWolf"), ImVec2(totalWidth, totalHeight));
        bool isHovered = IsItemHovered();

        float targetHover = isHovered ? 1.0f : 0.0f;
        hoverAnim += (targetHover - hoverAnim) * io.DeltaTime * 10.0f;
        float currentRadius = buttonRadius + hoverAnim * 4.0f;
        float time = ImGui::GetTime();

        DrawAnimatedFire(dl, center, currentRadius, time);

        dl->AddCircleFilled(ImVec2(center.x + 2, center.y + 3), currentRadius, IM_COL32(0, 0, 0, 90), 48);
        dl->AddCircleFilled(center, currentRadius, IM_COL32(16, 10, 36, 255), 48);
        dl->AddCircleFilled(center, currentRadius - 3.0f, IM_COL32(28, 16, 58, 255), 48);
        dl->AddCircle(center, currentRadius - 1.0f, IM_COL32(255, 240, 200, (int)(45 + 45 * hoverAnim)), 48, 1.4f);
        dl->AddCircle(center, currentRadius, IM_COL32(248, 198, 92, (int)(190 + 60 * hoverAnim)), 48, 2.4f);

        static GLuint logoTex = LoadTextureFromMemory(logo_png, logo_png_len);
        if (logoTex) {
            float logoSize = currentRadius * 1.95f;
            ImVec2 logoMin(center.x - logoSize * 0.5f, center.y - logoSize * 0.5f);
            ImVec2 logoMax(center.x + logoSize * 0.5f, center.y + logoSize * 0.5f);
            dl->AddImageRounded((ImTextureID)(intptr_t)logoTex, logoMin, logoMax,
                                ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 235), logoSize * 0.5f);
        } else {
            ImVec2 fallback = CalcTextSize(O("UltimateEngine"));
            dl->AddText(ImVec2(center.x - fallback.x * 0.5f, center.y - fallback.y * 0.5f),
                        IM_COL32(252, 248, 255, 255), O("UltimateEngine"));
        }

        if (IsItemActive() && IsMouseDragging(0)) {
            isDragging = true;
            buttonPos.x += io.MouseDelta.x;
            buttonPos.y += io.MouseDelta.y;
            buttonPos.x = ImClamp(buttonPos.x, 0.0f, (float)Width - totalWidth);
            buttonPos.y = ImClamp(buttonPos.y, 0.0f, (float)Height - totalHeight);
        }

        if (IsItemHovered() && IsMouseReleased(0) && !isDragging) {
            g_menu.isOpen = !g_menu.isOpen;
        }

        if (!IsItemActive()) isDragging = false;
    }
    End();
    PopStyleVar(2);
    PopStyleColor();
}

static bool first_time = true;
INLINE void DrawLogin(ImGuiIO& io) {
    if (IsLoggedIn()) return DrawMenu(io);

    SetNextWindowPos(ImVec2(0, 0));
    SetNextWindowSize(io.DisplaySize);
    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.035f, 0.025f, 0.068f, 0.97f));
    Begin(O("##Overlay"), nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings);
    PopStyleColor();

    float cardW = 580;
    float cardH = 420;

    SetNextWindowSize(ImVec2(cardW, cardH), ImGuiCond_Always);
    SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.066f, 0.042f, 0.145f, 0.98f));
    PushStyleVar(ImGuiStyleVar_WindowRounding, 24.0f);
    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

    Begin(O("##LoginCard"), nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);

    ImDrawList* dl = GetWindowDrawList();
    ImVec2 winPos = GetWindowPos();
    DrawLiquidGlass(dl, winPos, ImVec2(winPos.x + cardW, winPos.y + cardH), 24.0f, 1.0f, true);

    SetWindowFontScale(1.4f);
    ImVec2 titleSize = CalcTextSize(O("Ultimate Engine"));
    dl->AddText(ImVec2(winPos.x + (cardW - titleSize.x) * 0.5f, winPos.y + 30), Theme::CyanAccent, O("Ultimate Engine"));
    SetWindowFontScale(1.0f);

    ImVec2 subSize = CalcTextSize(O("Premium 8 Ball Pool Mod"));
    dl->AddText(ImVec2(winPos.x + (cardW - subSize.x) * 0.5f, winPos.y + 70), Theme::TextMuted, O("Premium 8 Ball Pool Mod"));

    SetCursorPosY(130);
    if (!ERROR_MESSAGE.empty()) {
        SetCursorPosX(30);
        PushTextWrapPos(cardW - 30);
        TextColored(ImVec4(1.0f, 0.42f, 0.52f, 1.0f), "%s", ERROR_MESSAGE.c_str());
        PopTextWrapPos();
        Dummy(ImVec2(0, 15));
    }

    if (is_logging_in) {
        SetCursorPosY(180);
        static float spinner_angle = 0.0f;
        spinner_angle += io.DeltaTime * 5.0f;
        float spinner_size = 40.0f;
        ImVec2 spinnerCenter = ImVec2(winPos.x + cardW * 0.5f, winPos.y + 220);

        for (int i = 0; i < 12; i++) {
            float angle = spinner_angle + (i * PI * 2.0f / 12.0f);
            float alpha = (float)(12 - i) / 12.0f;
            ImVec2 dotPos = ImVec2(
                spinnerCenter.x + cosf(angle) * spinner_size,
                spinnerCenter.y + sinf(angle) * spinner_size
            );
            dl->AddCircleFilled(dotPos, 6.0f, IM_COL32(248, 198, 92, (int)(alpha * 255)));
        }

        ImVec2 loadingSize = CalcTextSize(O("Authenticating..."));
        SetCursorPosX((cardW - loadingSize.x) * 0.5f);
        SetCursorPosY(290);
        TextColored(ImVec4(0.97f, 0.78f, 0.36f, 1.0f), O("Authenticating..."));
    } else {
        SetCursorPosY(160);
        ImVec2 infoSize = CalcTextSize(O("Copy your license key and tap login"));
        SetCursorPosX((cardW - infoSize.x) * 0.5f);
        TextColored(ImVec4(0.76f, 0.71f, 0.85f, 0.90f), O("Copy your license key and tap login"));

        Dummy(ImVec2(0, 50));
        bool AutoLogin = first_time && !persistent_string["key"].empty();

        SetCursorPosX(40);
        if (AutoLogin || Button(O("LOGIN WITH CLIPBOARD"), ImVec2(cardW - 80, 65))) {
            JNIEnv* env;
            jint getEnvResult = VM->GetEnv((void**)&env, JNI_VERSION_1_6);
            if (getEnvResult == JNI_EDETACHED) {
                if (VM->AttachCurrentThread(&env, nullptr) != 0) ERROR_MESSAGE = O("Failed to attach thread to JVM");
            } else if (getEnvResult != JNI_OK) {
                ERROR_MESSAGE = O("Failed to get JNIEnv");
            } else {
                std::thread([](std::string androidId, std::string key) {
                    Login(androidId, key);
                }, getAndroidID(env), AutoLogin ? persistent_string["key"] : getClipboard(env)).detach();
            }
            first_time = false;
        }

        Dummy(ImVec2(0, 35));
        ImVec2 helpSize = CalcTextSize(O("Your key will be read from clipboard"));
        SetCursorPosX((cardW - helpSize.x) * 0.5f);
        TextColored(ImVec4(0.56f, 0.51f, 0.66f, 0.82f), O("Your key will be read from clipboard"));
    }

    End();
    PopStyleVar(3);
    PopStyleColor();
    End();
}

INLINE void SetupImgui() {
    PACKAGE_NAME = string(getcmdline());
    ImGui::CreateContext();
    auto& style = ImGui::GetStyle();
    auto& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_IsTouchScreen;
    switch_theme(current_theme);
    load_persistence();
    load_imgui_style();

    static string INI_PATH = O("/data/user_de/0/") + PACKAGE_NAME + O("/no_backup/.ini");
    io.IniFilename = persistent_bool["bImguiAutoSave"] ? INI_PATH.c_str() : nullptr;
    io.ConfigWindowsMoveFromTitleBarOnly = persistent_bool["bMoveOnlyWithTitleBar"];

    ImFontConfig font_cfg;
    font_cfg.SizePixels = persistent_float["fFontScale"] > 0 ? persistent_float["fFontScale"] : 18.0f;
    font_cfg.FontDataOwnedByAtlas = false;

    static const ImWchar arabic_ranges[] = {
        0x0020, 0x00FF,
        0x0600, 0x06FF,
        0x0750, 0x077F,
        0x08A0, 0x08FF,
        0xFB50, 0xFDFF,
        0xFE70, 0xFEFF,
        0
    };

    if (sizeof(segoeui_ttf) > 0) {
        io.Fonts->AddFontFromMemoryTTF((void*)segoeui_ttf, (int)sizeof(segoeui_ttf), font_cfg.SizePixels, &font_cfg, arabic_ranges);
    } else {
        io.Fonts->AddFontDefault(&font_cfg);
    }

    ImGui_ImplAndroid_Init();
    ImGui_ImplOpenGL3_Init(O("#version 300 es"));

    bImguiSetup = true;
}

DEFINES(EGLBoolean, Draw, EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &Width);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &Height);

    if (Width <= 0 || Height <= 0) return _Draw(dpy, surface);

    screenCenter = Vector2(Width / 2, Height / 2);
    if (!bImguiSetup) SetupImgui();

    ImGuiIO& io = ImGui::GetIO();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(Width, Height);
    ImGui::NewFrame();

    if (!is_segv_handler_active()) setup_global_segv_handler();
    if (IsLoggedIn()) {
        if (persistent_bool[O("bAutoQueue")]) {
            DrawToggleButton(true);
        } else if (AutoPlay::bAutoPlaySwitch || AutoPlay::bAutoAimSwitch) {
            DrawToggleButton(false);
        }
        DrawFloatingButton(io);
        DrawMenu(io);
    } else {
        DrawLogin(io);
    }

    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    ImGui_ClearHoverEffect();

    return _Draw(dpy, surface);
}

void __IMGUI__() {
    create_directory_recursive(CONC(O("/data/user_de/0/"), PACKAGE_NAME.c_str(), O("/no_backup")));
}
