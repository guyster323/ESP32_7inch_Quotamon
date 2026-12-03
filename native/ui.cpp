#include "ui.h"
#include "generated/assets.h"
#include "character_motion.h"
#include "sprite_decoder.h"
#include "generated/translations.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>

extern "C" {
LV_FONT_DECLARE(font_ko14);
LV_FONT_DECLARE(font_ko16);
LV_FONT_DECLARE(font_ko20);
LV_FONT_DECLARE(font_pixel25);
LV_FONT_DECLARE(font_pixel40);
}
namespace monitor {
namespace {
constexpr unsigned BG=0x081019, PANEL=0x101c29, BORDER=0x29414a;
constexpr unsigned TEXT=0xf7fbf7, MUTED=0x8ea8a8, TRACK=0xdee7de;
constexpr unsigned GREEN=0x19d79c, BLUE=0x65bbff, AMBER=0xffcb66, RED=0xff817f;
constexpr unsigned RESET=0xd7f6ea, ZONE=0xb7dcff;
Snapshot current;
Settings committed, draft;
int page=-1, refreshCount=0;
int homePage=0;
CommitCallback onCommit=nullptr;
LanguageCallback onLanguage=nullptr;
ActionCallback onRefresh=nullptr, onPairingStart=nullptr, onPairingForget=nullptr, onEditing=nullptr;
ActionCallback onPhonePairingStart=nullptr,onPhonePairingForget=nullptr,onPairingCancel=nullptr;
bool phonePairingScreen=false,pairedTrial=false,trialAvailable=false,trialBonded=false,trialConnected=false;
lv_obj_t* pairedTrialLabel=nullptr;
bool pairedPresenceMode=false;
PairingCallback onPairedPresenceChanged=nullptr;
PairedPresenceStatus pairedPresenceStatus;
lv_obj_t* pairedPresenceCheck=nullptr;
std::string feedback;
uint32_t feedbackAt=0;
PairingCallback onPairingConfirm=nullptr;
std::vector<bool> accountDraft;
std::vector<std::string> accountDraftIds;
lv_obj_t *detailLimits=nullptr, *detailTickets=nullptr;
std::array<int,5> visible{{-1,-1,-1,-1,-1}};
lv_obj_t *root=nullptr, *back=nullptr, *save=nullptr, *cancel=nullptr, *footer=nullptr;
lv_obj_t *intervalLabel=nullptr, *brightnessLabel=nullptr;
lv_obj_t *timeInput=nullptr,*timeInputValue=nullptr;
std::string timeDigits;
int timeInputRow=0;
bool replaceTimeDigits=true;
struct Meter { lv_obj_t *outer=nullptr, *fill=nullptr, *dark=nullptr, *light=nullptr, *track=nullptr; int width=0,height=0; const lv_font_t* font=&font_pixel25; };
struct Card {
    lv_obj_t* obj=nullptr; lv_obj_t* image=nullptr; lv_obj_t* note=nullptr; lv_obj_t* extra=nullptr;
    std::array<Meter,2> bars;
    std::array<lv_obj_t*,2> creditRows{};
    std::array<Meter,2> planBars;
};
std::array<Card,5> cards;
struct AnimatedCharacter {
    lv_obj_t* image=nullptr;
    int account=0, x=0, y=0;
    int offsetX=0, offsetY=0;
    uint32_t seed=0;
    bool blink=false;
};
// Only the visible page is registered. These slots and one timer are reused.
std::array<AnimatedCharacter,5> characters;
size_t characterCount=0;
lv_timer_t* characterTimer=nullptr;
bool displayAwake=true;
const char* tr(const char* key) { return i18n::text(key,(page==-2||page==-7||page==-8||page==-9)?draft.language:committed.language); }
std::string translated(const std::string& key) { return tr(key.c_str()); }
std::string formatted(const char* key,int value) { char b[160];std::snprintf(b,sizeof(b),tr(key),value);return b; }
lv_color_t color(unsigned value) { return lv_color_hex(value); }
lv_obj_t* box(lv_obj_t* parent,int x,int y,int w,int h,unsigned bg,unsigned border=0,int radius=0) {
    auto* o=lv_obj_create(parent); lv_obj_remove_style_all(o);
    lv_obj_set_pos(o,static_cast<lv_coord_t>(x),static_cast<lv_coord_t>(y)); lv_obj_set_size(o,static_cast<lv_coord_t>(w),static_cast<lv_coord_t>(h));
    lv_obj_set_style_bg_color(o,color(bg),0); lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
    lv_obj_set_style_radius(o,static_cast<lv_coord_t>(radius),0);
    if(border) { lv_obj_set_style_border_color(o,color(border),0); lv_obj_set_style_border_width(o,1,0); }
    lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE); return o;
}
lv_obj_t* label(lv_obj_t* parent,int x,int y,int w,const char* value,const lv_font_t* font=&font_ko14,unsigned ink=TEXT,bool recolor=false) {
    auto* o=lv_label_create(parent); lv_obj_remove_style_all(o);
    lv_obj_set_style_text_font(o,font,0); lv_obj_set_style_text_color(o,color(ink),0);
    lv_obj_set_pos(o,static_cast<lv_coord_t>(x),static_cast<lv_coord_t>(y)); lv_obj_set_width(o,static_cast<lv_coord_t>(w));
    lv_obj_set_height(o,font->line_height); lv_label_set_long_mode(o,LV_LABEL_LONG_DOT);
    lv_label_set_recolor(o,recolor); lv_label_set_text(o,value); return o;
}
void action(lv_event_t* e);
void showTimeInput(int row);
lv_obj_t* button(lv_obj_t* parent,int x,int y,int w,const char* text,int actionId,int height=48) {
    auto* o=box(parent,x,y,w,height,PANEL,BORDER,8);
    lv_obj_add_flag(o,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(o,color(0x223949),LV_STATE_PRESSED);
    const auto* font=lv_txt_get_width(text,static_cast<uint32_t>(std::strlen(text)),&font_ko16,0,LV_TEXT_FLAG_NONE)>w-12?&font_ko14:&font_ko16;
    auto* t=label(o,0,0,w,text,font); lv_obj_center(t);
    lv_obj_set_style_text_align(t,LV_TEXT_ALIGN_CENTER,0);
    lv_obj_add_event_cb(o,action,LV_EVENT_CLICKED,reinterpret_cast<void*>(static_cast<intptr_t>(actionId)));
    return o;
}
void languagePicker(lv_obj_t* parent,lv_coord_t x,lv_coord_t y,lv_coord_t width,lv_coord_t height,const std::string& language,int actionId) {
    auto* picker=lv_dropdown_create(parent);
    lv_obj_set_pos(picker,x,y);
    lv_obj_set_size(picker,width,height);
    lv_dropdown_set_options_static(picker,i18n::options);
    lv_obj_set_style_bg_color(picker,color(PANEL),0);
    lv_obj_set_style_border_color(picker,color(BORDER),0);
    lv_obj_set_style_border_width(picker,1,0);
    lv_obj_set_style_radius(picker,8,0);
    lv_obj_set_style_text_color(picker,color(TEXT),0);
    lv_obj_set_style_text_color(picker,color(MUTED),LV_PART_INDICATOR);
    lv_obj_set_style_text_font(picker,&lv_font_montserrat_14,LV_PART_INDICATOR);
    lv_obj_set_style_text_font(picker,height<42?&font_ko14:&font_ko16,0);
    auto* list=lv_dropdown_get_list(picker);
    lv_obj_set_style_bg_color(list,color(PANEL),0);
    lv_obj_set_style_border_color(list,color(BORDER),0);
    lv_obj_set_style_text_color(list,color(TEXT),0);
    lv_obj_set_style_bg_color(list,color(0x223949),LV_PART_SELECTED|LV_STATE_CHECKED);
    lv_obj_set_style_text_color(list,color(TEXT),LV_PART_SELECTED|LV_STATE_CHECKED);
    lv_obj_set_style_text_font(list,&font_ko16,0);
    lv_obj_set_style_text_line_space(list,12,0);
    lv_dropdown_set_selected(picker,static_cast<uint16_t>(i18n::index(language)));
    lv_obj_add_event_cb(picker,action,LV_EVENT_VALUE_CHANGED,reinterpret_cast<void*>(static_cast<intptr_t>(actionId)));
}
unsigned meterColor(double value,int index) {
    if(value>=0&&value<=10) return RED;
    if(value>=0&&value<=20) return AMBER;
    switch(current.accounts[index].provider) {
        case Provider::Cursor: return BLUE;
        case Provider::Claude: return 0xffa765;
        case Provider::Grok: return 0xd886ff;
        case Provider::Copilot: return 0xab8cff;
        default: return GREEN;
    }
}
Meter meter(lv_obj_t* parent,int x,int y,int w,int h,const Pool& p,int index) {
    auto* outer=box(parent,x,y,w,h,0x0f1f29,BORDER,2);
    Meter m; m.outer=outer; m.width=w-4; m.height=h; m.font=h>=66?&font_pixel40:&font_pixel25; m.track=box(outer,2,2,w-4,h-4,TRACK);
    label(m.track,4,1,w-12,p.name.c_str(),&font_ko14,0x081010);
    m.dark=label(m.track,4,h-m.font->line_height-6,w-12,"",m.font,0x081010);
    lv_obj_set_style_text_align(m.dark,LV_TEXT_ALIGN_RIGHT,0);
    m.fill=box(m.track,0,0,w-4,h-4,meterColor(p.remaining,index));
    // Default LVGL parent clipping gives white text only where the fill exists.
    label(m.fill,4,1,w-12,p.name.c_str(),&font_ko14,TEXT);
    m.light=label(m.fill,4,h-m.font->line_height-6,w-12,"",m.font,TEXT);
    lv_obj_set_style_text_align(m.light,LV_TEXT_ALIGN_RIGHT,0);
    return m;
}
void setMeter(Meter& m,const Pool& p,int index,bool valid) {
    if(!m.fill) return;
    char buf[24]; double value=valid?p.remaining:-1;
    if(value>0&&value<1) std::snprintf(buf,sizeof(buf),"<1%%");
    else if(value>=0) std::snprintf(buf,sizeof(buf),"%d%%",static_cast<int>(std::floor(std::clamp(value,0.0,100.0))));
    else std::snprintf(buf,sizeof(buf),"--");
    const int h=m.height;
    auto* f=value==-2||(value>0&&value<1)?(h>=66?&font_ko20:&font_ko16):m.font;
    lv_obj_set_style_text_font(m.dark,f,0); lv_obj_set_style_text_font(m.light,f,0);
    for(auto* text:{m.dark,m.light}) {
        lv_obj_set_height(text,f->line_height);
        lv_obj_set_y(text,static_cast<lv_coord_t>(h-f->line_height-6));
        lv_label_set_text(text,value==-2?tr("무제한"):buf);
    }
    int width=value>=0 ? static_cast<int>(std::lround(m.width*std::clamp(value,0.0,100.0)/100.0)):0;
    lv_obj_set_width(m.fill,static_cast<lv_coord_t>(std::max(1,width)));
    lv_obj_set_style_bg_color(m.fill,color(meterColor(value,index)),0);
    if(width==0) lv_obj_add_flag(m.fill,LV_OBJ_FLAG_HIDDEN); else lv_obj_clear_flag(m.fill,LV_OBJ_FLAG_HIDDEN);
}
CharacterState characterState(const Account& a,bool connected) {
    int state=0; double minimum=100;
    for(int j=0;j<a.poolCount;j++) if(a.pools[j].remaining>=0) minimum=std::min(minimum,a.pools[j].remaining);
    if(!connected||a.state==SourceState::Unknown) state=4;
    else if(a.state==SourceState::Stale) state=5;
    else if(minimum==0) state=3;
    else if(minimum<=10) state=2;
    else if(minimum<=20) state=1;
    return static_cast<CharacterState>(state);
}
const lv_img_dsc_t* characterFrame(const Account& a,CharacterState state,bool expression) {
    const auto index=static_cast<unsigned>(state);
    const unsigned frame=expression?1u:0u;
    switch(a.provider) {
        case Provider::Cursor: return cursor_animation[index][frame];
        case Provider::Claude: return claude_animation[index][frame];
        case Provider::Grok: return grok_animation[index][frame];
        case Provider::Copilot: return copilot_animation[index][frame];
        default: return codex_animation[index][frame];
    }
}
const lv_img_dsc_t* sprite(int,const Account& a,bool connected) {
    return characterFrame(a,characterState(a,connected),false);
}
void drawCopilotBlink(lv_event_t* event) {
    const auto& actor=*static_cast<AnimatedCharacter*>(lv_event_get_user_data(event));
    if(!actor.blink) return;
    auto* ctx=lv_event_get_draw_ctx(event);
    lv_area_t bounds; lv_obj_get_coords(actor.image,&bounds);
    const unsigned zoom=lv_img_get_zoom(actor.image);
    // Native pixel eyelids preserve the original bitmap. Coordinates are in
    // its 88x108 idle face; pivot (0,0) keeps card and 2x detail aligned.
    auto rect=[&](int x,int y,int w,int h,unsigned ink) {
        lv_area_t area={static_cast<lv_coord_t>(bounds.x1+x*zoom/256),
                        static_cast<lv_coord_t>(bounds.y1+y*zoom/256),
                        static_cast<lv_coord_t>(bounds.x1+(x+w)*zoom/256-1),
                        static_cast<lv_coord_t>(bounds.y1+(y+h)*zoom/256-1)};
        lv_draw_rect_dsc_t dsc; lv_draw_rect_dsc_init(&dsc);
        dsc.bg_color=color(ink); dsc.bg_opa=LV_OPA_COVER;
        lv_draw_rect(ctx,&dsc,&area);
    };
    rect(38,45,11,15,0x081018); rect(53,45,11,15,0x081018);
    rect(40,53,7,2,0xd6ffff); rect(55,53,6,2,0xd6ffff);
}
void animateCharacters() {
    if(!displayAwake)return;
    const uint32_t now=lv_tick_get();
    for(size_t i=0;i<characterCount;i++) {
        auto& actor=characters[i];
        if(actor.account<0||static_cast<size_t>(actor.account)>=current.accounts.size()) continue;
        const auto& account=current.accounts[actor.account];
        const auto state=characterState(account,current.connected);
        const auto pose=characterPose(state,static_cast<unsigned>(account.provider),actor.seed,now);
        const auto* frame=characterFrame(account,state,pose.expression);
        if(lv_img_get_src(actor.image)!=frame) lv_img_set_src(actor.image,frame);
        // Quantized screen pixels keep pixel art crisp at both display sizes.
        const int scale=lv_img_get_zoom(actor.image)>=512?2:1;
        const int offsetX=pose.x*scale,offsetY=pose.y*scale;
        if(offsetX!=actor.offsetX||offsetY!=actor.offsetY) {
            actor.offsetX=offsetX;
            actor.offsetY=offsetY;
            lv_obj_set_pos(actor.image,static_cast<lv_coord_t>(actor.x+offsetX),
                static_cast<lv_coord_t>(actor.y+offsetY));
        }
        const bool blink=account.provider==Provider::Copilot&&state==CharacterState::Idle&&pose.expression;
        if(actor.blink!=blink) { actor.blink=blink; lv_obj_invalidate(actor.image); }
    }
}
void trackCharacter(lv_obj_t* image,int account,int x,int y) {
    if(characterCount>=characters.size()) return;
    auto& actor=characters[characterCount++]; actor={};
    actor.image=image; actor.account=account; actor.x=x; actor.y=y;
    lv_obj_set_pos(image,static_cast<lv_coord_t>(x),static_cast<lv_coord_t>(y));
    // Stable across snapshots, detail navigation and account reordering.
    actor.seed=2166136261u;
    for(unsigned char c:current.accounts[account].id) { actor.seed^=c; actor.seed*=16777619u; }
    lv_img_set_antialias(image,false); lv_img_set_pivot(image,0,0);
    lv_obj_clear_flag(image,LV_OBJ_FLAG_CLICKABLE);
    if(current.accounts[account].provider==Provider::Copilot)
        lv_obj_add_event_cb(image,drawCopilotBlink,LV_EVENT_DRAW_MAIN_END,&actor);
    if(characterTimer&&displayAwake) lv_timer_resume(characterTimer);
}
std::string resetName(const std::string& name) {
    return name=="WEEKLY"?"W":name=="MONTHLY"?"M":name;
}
// Compact provider countdowns use d/h/m; unknown and pending text stays neutral.
double resetMinutes(const std::string& text) {
    double total=0, value=0; bool digits=false, found=false;
    for(char c:text) {
        if(c>='0'&&c<='9') { value=value*10+c-'0'; digits=true; }
        else if(digits&&(c=='d'||c=='h'||c=='m')) {
            total+=value*(c=='d'?1440:c=='h'?60:1); value=0; digits=false; found=true;
        } else if(c!=' ') return -1;
    }
    return found&&!digits?total:-1;
}
unsigned countdownColor(double minutes,double maximum) {
    if(!std::isfinite(minutes)||minutes<0) return MUTED;
    double red=std::clamp(minutes/maximum,0.0,1.0);
    red=1-red;
    unsigned ink=0;
    for(int shift:{16,8,0}) {
        const double start=(GREEN>>shift)&255, end=(RED>>shift)&255;
        ink|=static_cast<unsigned>(std::lround(start+(end-start)*red))<<shift;
    }
    return ink;
}
struct PlanWindow {
    const Pool* pool=nullptr;
    std::string name;
    int minutes=0;
};
std::array<PlanWindow,2> planWindows(const Account& a) {
    if(a.provider==Provider::Cursor||a.provider==Provider::Copilot) {
        for(int j=0;j<a.poolCount;j++)
            if(!a.pools[j].reset.empty()&&a.pools[j].reset!="시각 미확인")
                return {PlanWindow{&a.pools[j],"M",30*1440},PlanWindow{}};
        return {PlanWindow{nullptr,"M",30*1440},PlanWindow{}};
    }
    std::array<PlanWindow,2> windows{};
    for(int j=0;j<a.poolCount;j++) {
        const auto& p=a.pools[j];
        if(p.name=="5H") windows[0]={&p,"5H",300};
        if(p.name=="WEEKLY") windows[1]={&p,"W",7*1440};
        if(p.name=="MONTHLY"&&!windows[1].minutes) windows[1]={&p,"M",30*1440};
    }
    if(!windows[0].minutes) std::swap(windows[0],windows[1]);
    return windows;
}
constexpr int PLAN_HEIGHT=20;
constexpr int METER_GAP=4;
constexpr int CARD_METER_X=108;
Meter planBar(lv_obj_t* parent) {
    Meter bar;
    bar.outer=box(parent,0,0,1,PLAN_HEIGHT,0x223949,0,3);
    lv_obj_set_style_clip_corner(bar.outer,true,0);
    bar.light=label(bar.outer,0,0,1,"",&font_ko14,TEXT);
    bar.fill=box(bar.outer,0,0,1,PLAN_HEIGHT,TRACK);
    bar.dark=label(bar.fill,0,0,1,"",&font_ko14,0x081010);
    for(auto* item:{bar.light,bar.dark}) {
        lv_obj_set_y(item,(PLAN_HEIGHT-font_ko14.line_height)/2);
        lv_obj_set_style_text_align(item,LV_TEXT_ALIGN_CENTER,0);
    }
    lv_obj_add_flag(bar.outer,LV_OBJ_FLAG_HIDDEN);
    return bar;
}
bool updatePlanBars(std::array<Meter,2>& bars,const Account& account,int x,int y,int width,int quotaX) {
    const auto windows=planWindows(account);
    const bool show=committed.showReset&&current.connected&&account.state==SourceState::Ready&&windows[0].minutes;
    const bool paired=windows[1].minutes>0;
    if(!paired&&(windows[0].name=="M"||windows[0].name=="W")) {
        width-=quotaX-x;
        x=quotaX;
    }
    const int firstWidth=paired?(width-METER_GAP)/2:width;
    for(int k=0;k<2;k++) {
        auto& bar=bars[k];
        const auto& window=windows[k];
        if(!show||!window.minutes) {
            lv_obj_add_flag(bar.outer,LV_OBJ_FLAG_HIDDEN);
            continue;
        }
        const int w=k?width-firstWidth-METER_GAP:firstWidth;
        const auto reset=window.pool?window.pool->reset:"";
        const auto minutes=resetMinutes(reset);
        const int fill=static_cast<int>(std::lround(w*std::clamp(minutes/window.minutes,0.0,1.0)));
        const auto caption=window.name+" "+(minutes==0?"0m":reset.empty()?tr("미확인"):translated(reset));
        lv_obj_set_pos(bar.outer,static_cast<lv_coord_t>(k?x+firstWidth+METER_GAP:x),static_cast<lv_coord_t>(y));
        lv_obj_set_width(bar.outer,static_cast<lv_coord_t>(w));
        for(auto* item:{bar.light,bar.dark}) {
            lv_obj_set_width(item,static_cast<lv_coord_t>(w));
            lv_label_set_text(item,caption.c_str());
        }
        lv_obj_set_width(bar.fill,static_cast<lv_coord_t>(std::max(1,fill)));
        if(fill) lv_obj_clear_flag(bar.fill,LV_OBJ_FLAG_HIDDEN);
        else lv_obj_add_flag(bar.fill,LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(bar.outer,LV_OBJ_FLAG_HIDDEN);
    }
    return show;
}
std::string note(int index) {
    const auto& a=current.accounts[index];
    if(!current.connected) return tr("연결 대기 · 데이터 없음");
    if(a.state==SourceState::Unknown) return a.sourceNote.empty()?tr("확인 불가 · 수집 상태 확인"):translated(a.sourceNote);
    if(a.state==SourceState::Stale) return tr("오래된 정보 · 마지막 수집 확인");
    if(!committed.showReset) return translated(a.plan);
    if(!a.poolCount) return translated(a.plan);
    const auto& p=a.pools[0];
    if(p.remaining==-1) return tr("일부 잔여량 미확인");
    if(p.remaining==-2) return tr("무제한 · 제공된 정책 기준");
    return resetName(p.name)+" "+(p.reset.empty()?tr("미확인"):translated(p.reset));
}
void footerText() {
    if(!footer) return;
    std::string text=current.connected?formatted("Orca · BLE 연결 · %d초 갱신",committed.pollSeconds):tr("Orca 연결 대기 · 표시 데이터 삭제됨");
    if(current.mock) text=std::string(tr("예시 데이터"))+" · "+text;
    if(!feedback.empty()&&lv_tick_get()-feedbackAt<8000) text=feedback;
    if(current.connected&&committed.showUpdated)
        text+=" | "+std::string(tr("최근 갱신"))+" "+translated(current.refreshed);
    int enabled=0; for(const auto& a:current.accounts) if(a.enabled) ++enabled;
    if(enabled>5) text+=" | "+std::to_string(homePage+1)+" / "+std::to_string((enabled+4)/5);
    lv_label_set_text(footer,text.c_str());
}
void createFooter() {
    footer=label(root,20,456,760,"",&font_ko14,MUTED);
}
bool hasCreditInfo(const Account& account) {
    return account.resetCreditsKnown||!account.resetCredits.empty();
}
std::vector<ResetCredit> orderedCredits(const Account& account) {
    auto credits=account.resetCredits;
    std::stable_sort(credits.begin(),credits.end(),[](const ResetCredit& a,const ResetCredit& b) {
        if((a.expiresAt<0)!=(b.expiresAt<0)) return a.expiresAt>=0;
        return a.expiresAt<b.expiresAt;
    });
    return credits;
}
double creditSeconds(const ResetCredit& credit,std::time_t now) {
    return credit.expiresAt<0?-1:std::max(0.0,credit.expiresAt-now);
}
std::string creditRemain(double seconds) {
    if(seconds<0) return "--";
    if(seconds>=86400) return std::to_string(static_cast<int>(std::lround(seconds/86400)))+"d+";
    if(seconds>=3600) return std::to_string(static_cast<int>(std::lround(seconds/3600)))+"h+";
    return std::to_string(static_cast<int>(seconds/60))+"m";
}
std::string creditHeading(const Account& account) {
    long long total=0;
    for(const auto& credit:account.resetCredits) total+=credit.count;
    return "Reset Tickets "+std::to_string(total)+" ea";
}
std::string creditDetails(const Account& account) {
    const auto credits=orderedCredits(account);
    const auto now=std::time(nullptr);
    std::string result;
    for(size_t k=0;k<std::min<size_t>(credits.size(),2);k++) {
        const auto seconds=creditSeconds(credits[k],now);
        char ink[10];
        std::snprintf(ink,sizeof(ink),"#%06x ",countdownColor(seconds/60,14*1440));
        if(k) result+=" | ";
        result+=std::string(ink)+(k?"Next ":"Ticket1 ")+creditRemain(seconds)+"#";
    }
    return result;
}
void updateNote(Card& c,int account) {
    const auto& owned=current.accounts[account];
    const int width=lv_obj_get_width(c.obj)-20,height=lv_obj_get_height(c.obj);
    const int noteY=height-PLAN_HEIGHT-2;
    const bool showPlan=updatePlanBars(c.planBars,owned,10,noteY,width,CARD_METER_X);
    if(showPlan) {
        lv_obj_add_flag(c.note,LV_OBJ_FLAG_HIDDEN);
        lv_label_set_text(c.note,"");
    } else {
        lv_obj_clear_flag(c.note,LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_y(c.note,static_cast<lv_coord_t>(noteY));
        lv_label_set_text(c.note,note(account).c_str());
    }
    int creditY=noteY-METER_GAP;
    if(c.creditRows[0]) {
        const int line=lv_font_montserrat_14.line_height;
        creditY-=c.creditRows[1]?2*line:line;
        lv_obj_set_y(c.creditRows[0],static_cast<lv_coord_t>(creditY));
        lv_label_set_text(c.creditRows[0],creditHeading(owned).c_str());
        if(c.creditRows[1]) {
            lv_obj_set_y(c.creditRows[1],static_cast<lv_coord_t>(creditY+line));
            lv_label_set_text(c.creditRows[1],creditDetails(owned).c_str());
        }
    }
    if(c.extra) lv_obj_set_y(c.extra,static_cast<lv_coord_t>(creditY-21));
}
void updateCards() {
    lv_obj_update_layout(root);
    for(int i=0;i<5;i++) {
        auto& c=cards[i]; if(!c.obj||visible[i]<0) continue;
        int account=visible[i]; const auto& a=current.accounts[account];
        const bool valid=current.connected&&a.state!=SourceState::Unknown;
        updateNote(c,account);
        for(int j=0;j<std::min(a.poolCount,2);j++) setMeter(c.bars[j],a.pools[j],account,valid);
        double minimum=100; for(int j=0;j<a.poolCount;j++) if(a.pools[j].remaining>=0) minimum=std::min(minimum,a.pools[j].remaining);
        unsigned ink=!valid?MUTED:a.state==SourceState::Stale?AMBER:minimum<=10?RED:minimum<=20?AMBER:RESET;
        lv_obj_set_style_text_color(c.note,color(ink),0);
    }
    footerText();
    animateCharacters();
}
void newPage() {
    if(characterTimer) lv_timer_pause(characterTimer);
    characterCount=0; characters={};
    lv_obj_t* old=root; root=lv_obj_create(nullptr); lv_obj_remove_style_all(root);
    lv_obj_set_style_bg_color(root,color(BG),0); lv_obj_set_style_bg_opa(root,LV_OPA_COVER,0);
    lv_obj_clear_flag(root,LV_OBJ_FLAG_SCROLLABLE); lv_scr_load(root);
    if(old) lv_obj_del(old);
    cards={}; back=save=cancel=footer=nullptr; detailLimits=detailTickets=nullptr;
    timeInput=timeInputValue=nullptr;
    pairedTrialLabel=pairedPresenceCheck=nullptr;
}
void card(int slot,int i,int x,int y,int w,int h) {
    auto& c=cards[slot]; const auto& a=current.accounts[i];
    c.obj=box(root,x,y,w,h,PANEL,BORDER,8); lv_obj_add_flag(c.obj,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(c.obj,color(0x1b3040),LV_STATE_PRESSED);
    lv_obj_add_event_cb(c.obj,action,LV_EVENT_CLICKED,reinterpret_cast<void*>(static_cast<intptr_t>(100+i)));
    std::string badgeText;
    if(a.poolCount>2&&h<300) badgeText="+"+std::to_string(a.poolCount-2);
    const int badgeW=badgeText.empty()?0:static_cast<int>(lv_txt_get_width(badgeText.c_str(),static_cast<uint32_t>(badgeText.size()),&font_ko14,0,LV_TEXT_FLAG_NONE))+12;
    label(c.obj,10,4,w-20-(badgeW?badgeW+6:0),a.title.c_str(),&font_ko16);
    if(badgeW) {
        auto* badge=label(c.obj,w-10-badgeW,5,badgeW,badgeText.c_str(),&font_ko14,ZONE);
        lv_obj_set_style_text_align(badge,LV_TEXT_ALIGN_RIGHT,0);
    }
    int bodyY=h<210?(hasCreditInfo(a)&&h<=188?23:28):std::max(34,(h-108)/2);
    c.image=lv_img_create(c.obj); lv_img_set_pivot(c.image,0,0); lv_img_set_src(c.image,sprite(i,a,current.connected));
    trackCharacter(c.image,i,10,bodyY);
    const int mx=CARD_METER_X,mw=w-mx-10;
    for(int j=0;j<std::min(a.poolCount,2);j++) c.bars[j]=meter(c.obj,mx,bodyY+j*(51+METER_GAP),mw,51,a.pools[j],i);
    if(a.poolCount==1) {
        label(c.obj,mx,bodyY+62,mw,tr(a.plan.c_str()),&font_ko14,MUTED);
        label(c.obj,mx,bodyY+85,mw,tr("터치해서 상세 확인"),&font_ko14,MUTED);
    } else if(a.poolCount>2&&h>=300) {
        c.extra=label(c.obj,10,h-44,w-20,formatted("추가 %d개 한도 · 상세에서 확인",a.poolCount-2).c_str(),&font_ko14,MUTED);
    }
    c.note=label(c.obj,10,h-22,w-20,"",&font_ko14,RESET);
    for(auto& bar:c.planBars) bar=planBar(c.obj);
    if(hasCreditInfo(a))
        c.creditRows[0]=label(c.obj,h<=188?mx:10,0,h<=188?mw:w-20,"",&lv_font_montserrat_14,TEXT);
    if(!a.resetCredits.empty())
        c.creditRows[1]=label(c.obj,10,0,w-20,"",&lv_font_montserrat_14,TEXT,true);
}
void settingsLabels() {
    lv_label_set_text_fmt(intervalLabel,tr("%d초"),draft.pollSeconds);
    lv_label_set_text_fmt(brightnessLabel,"%d%%",draft.brightnessPercent);
}
void action(lv_event_t* e) {
    const int id=static_cast<int>(reinterpret_cast<intptr_t>(lv_event_get_user_data(e)));
    if(id>=100&&id<200) showDetail(id-100);
    else if(id==1) showHome();
    else if(id==2) { ++refreshCount; if(onRefresh) onRefresh(); notify(tr("Orca에 새로고침 요청됨")); }
    else if(id==3) showSettings();
    else if(id==4) {
        if(draft.sleepEnabled&&draft.sleepStartMinute==draft.sleepEndMinute) {
            showScreenSchedule();label(root,20,384,760,tr("시작과 종료 시각은 달라야 합니다."),&font_ko14,RED);return;
        }
        committed=draft;
        if(page==-3) for(auto& a:current.accounts) {
            auto found=std::find(accountDraftIds.begin(),accountDraftIds.end(),a.id);
            if(found!=accountDraftIds.end()) a.enabled=accountDraft[static_cast<size_t>(found-accountDraftIds.begin())];
        }
        if(onCommit) onCommit(committed,current);
        homePage=0; showHome();
    }
    else if(id==5) showHome();
    else if(id==6||id==7) { draft.pollSeconds=std::clamp(draft.pollSeconds+(id==6?-15:15),15,3600); settingsLabels(); }
    else if(id==8||id==9) { draft.brightnessPercent=std::clamp(draft.brightnessPercent+(id==8?-10:10),10,100); settingsLabels(); }
    else if(id>=10&&id<=13) {
        bool value=lv_obj_has_state(lv_event_get_target(e),LV_STATE_CHECKED);
        if(id==10) draft.showReset=value;
        else if(id==11) draft.showUpdated=value;
        else if(id==12) draft.showCredits=value;
        else draft.showSession=value;
    }
    else if(id==14) showAccounts();
    else if(id==15) { homePage=std::max(0,homePage-1); showHome(); }
    else if(id==16) { ++homePage; showHome(); }
    else if(id==17) { phonePairingScreen=false;if(onPairingStart) onPairingStart(); showPairingWait(); }
    else if(id==18||id==19) { if(onPairingConfirm) onPairingConfirm(id==18);if(phonePairingScreen)showPhonePairingWait();else showHome(); }
    else if(id==20) {
        page=-6;newPage();label(root,40,40,720,tr("저장된 PC 페어링을 지울까요?"),&font_ko20);
        label(root,40,130,720,tr("현재 연결이 끊어지고 Windows에서도 기존 장치를 제거해야 합니다."),&font_ko16,MUTED);
        button(root,40,340,344,tr("취소"),1);button(root,416,340,344,tr("페어링 지우기"),21);
    }
    else if(id==22||id==46) {
        const auto selected=lv_dropdown_get_selected(lv_event_get_target(e));
        if(selected>=i18n::languageCount)return;
        const auto* language=i18n::languages[selected];
        if(id==22) {
            draft.language=language;
            showSettings(true);
        } else if(committed.language!=language) {
            committed.language=language;
            if(onLanguage)onLanguage(committed.language);
            showHome();
        }
    }
    else if(id==23) showScreenSchedule();
    else if(id==24) showSettings(true);
    else if(id==25) draft.sleepEnabled=lv_obj_has_state(lv_event_get_target(e),LV_STATE_CHECKED);
    else if(id>=26&&id<=29) {
        int& minute=id<28?draft.sleepStartMinute:draft.sleepEndMinute;
        minute=(minute+((id%2)==0?-15:15)+1440)%1440;
        showScreenSchedule();
    }
    else if(id==30||id==31) showTimeInput(id-30);
    else if(id==32) {lv_obj_del(timeInput);timeInput=timeInputValue=nullptr;}
    else if(id==33) showPresenceSettings();
    else if(id==40) {if(onPhonePairingStart)onPhonePairingStart();showPhonePairingWait();}
    else if(id==41) {
        page=-6;newPage();label(root,40,40,720,tr("휴대폰 페어링만 지울까요?"),&font_ko20);
        label(root,40,130,720,tr("PC 페어링과 사용량 설정은 유지됩니다."),&font_ko16,MUTED);
        button(root,40,340,344,tr("취소"),42);button(root,416,340,344,tr("페어링 지우기"),43);
    }
    else if(id==42) {if(onPairingCancel)onPairingCancel();showPhonePairingWait();}
    else if(id==43) {if(onPhonePairingForget)onPhonePairingForget();showPhonePairingWait();}
    else if(id==44) {if(onPairingCancel)onPairingCancel();phonePairingScreen=false;showHome();}
    else if(id==45) {if(onPairedPresenceChanged)onPairedPresenceChanged(lv_obj_has_state(lv_event_get_target(e),LV_STATE_CHECKED));}
    else if(id==21) {if(onPairingForget)onPairingForget();if(onPairingStart)onPairingStart();showPairingWait();}
    else if(id>=200&&id<300) { const size_t i=static_cast<size_t>(id-200); if(i<accountDraft.size()) accountDraft[i]=lv_obj_has_state(lv_event_get_target(e),LV_STATE_CHECKED); }
}
void showTimeInput(int row) {
    timeInputRow=row;replaceTimeDigits=true;
    const int minute=row?draft.sleepEndMinute:draft.sleepStartMinute;
    char digits[5];std::snprintf(digits,sizeof(digits),"%02d%02d",minute/60,minute%60);timeDigits=digits;
    timeInput=box(root,0,0,800,480,BG);lv_obj_add_flag(timeInput,LV_OBJ_FLAG_CLICKABLE);
    label(timeInput,220,16,360,tr(row?"켜는 시각":"끄는 시각"),&font_ko20);
    label(timeInput,500,20,110,"HH:MM",&font_ko14,MUTED);
    timeInputValue=label(timeInput,220,54,360,"",&font_ko20);
    lv_obj_set_style_text_color(timeInputValue,color(BLUE),0);
    lv_obj_set_style_text_align(timeInputValue,LV_TEXT_ALIGN_CENTER,0);
    const std::string value=timeDigits.substr(0,2)+":"+timeDigits.substr(2);
    lv_label_set_text(timeInputValue,value.c_str());
    auto* keys=lv_btnmatrix_create(timeInput);
    static const char* map[]={"1","2","3","\n","4","5","6","\n","7","8","9","\n","<","0","OK",""};
    lv_btnmatrix_set_map(keys,map);lv_obj_set_pos(keys,220,94);lv_obj_set_size(keys,360,292);
    lv_obj_set_style_text_font(keys,&font_ko20,LV_PART_ITEMS);
    lv_obj_set_style_bg_color(keys,color(BG),0);lv_obj_set_style_border_width(keys,0,0);
    lv_obj_set_style_bg_color(keys,color(PANEL),LV_PART_ITEMS);
    lv_obj_set_style_text_color(keys,color(TEXT),LV_PART_ITEMS);
    lv_obj_add_event_cb(keys,[](lv_event_t* event) {
        const auto key=lv_btnmatrix_get_selected_btn(lv_event_get_target(event));
        if(key==LV_BTNMATRIX_BTN_NONE)return;
        if(key==11) {
            const int hour=timeDigits.size()==4?std::stoi(timeDigits.substr(0,2)):24;
            const int minute=timeDigits.size()==4?std::stoi(timeDigits.substr(2)):60;
            if(hour>23||minute>59) {lv_obj_set_style_text_color(timeInputValue,color(RED),0);return;}
            (timeInputRow?draft.sleepEndMinute:draft.sleepStartMinute)=hour*60+minute;
            showScreenSchedule();return;
        }
        if(replaceTimeDigits) {if(key!=9)timeDigits.clear();replaceTimeDigits=false;}
        if(key==9) {if(!timeDigits.empty())timeDigits.pop_back();}
        else {
            if(timeDigits.size()==4)timeDigits.clear();
            timeDigits+=key==10?'0':static_cast<char>('1'+key);
        }
        std::string value=timeDigits;value.append(4-value.size(),'_');value.insert(2,":");
        lv_label_set_text(timeInputValue,value.c_str());lv_obj_set_style_text_color(timeInputValue,color(TEXT),0);
    },LV_EVENT_VALUE_CHANGED,nullptr);
    button(timeInput,220,408,360,tr("취소"),32);
}
}
void init(const Snapshot& data) {
    initSpriteDecoder();
    if(!characterTimer) {
        characterTimer=lv_timer_create([](lv_timer_t*) {animateCharacters();},100,nullptr);
        lv_timer_pause(characterTimer);
    }
    current=data; homePage=0; showHome();
}
void apply(const Snapshot& data) {
    std::string selectedId=page>=0&&static_cast<size_t>(page)<current.accounts.size()?current.accounts[page].id:"";
    bool shapeChanged=data.accounts.size()!=current.accounts.size();
    for(size_t i=0;!shapeChanged&&i<data.accounts.size();i++) {
        const auto& a=data.accounts[i]; const auto& b=current.accounts[i];
        shapeChanged=a.id!=b.id||a.title!=b.title||a.enabled!=b.enabled||a.provider!=b.provider||a.poolCount!=b.poolCount||a.resetCredits.empty()!=b.resetCredits.empty()||hasCreditInfo(a)!=hasCreditInfo(b);
        for(int j=0;!shapeChanged&&j<std::clamp(a.poolCount,0,8);j++) shapeChanged=a.pools[j].name!=b.pools[j].name;
    }
    current=data;
    if(!current.connected) {
        current.accounts.clear();
        if(page>=-3) {showHome();return;}
    }
    for(auto& a:current.accounts) a.poolCount=std::clamp(a.poolCount,0,8);
    if(page==-1) { if(shapeChanged) showHome(); else updateCards(); }
    else if(page>=0) {
        auto found=std::find_if(current.accounts.begin(),current.accounts.end(),[&selectedId](const Account& a){return a.id==selectedId;});
        if(found!=current.accounts.end()) showDetail(static_cast<int>(found-current.accounts.begin())); else showHome();
    }
}
void showHome() {
    page=-1; newPage();
    label(root,20,17,270,tr("QUOTA  /  구독 잔여량"),&font_ko20);
    languagePicker(root,300,10,158,36,committed.language,46);
    button(root,564,10,112,tr("새로고침"),2,36); button(root,688,10,92,tr("설정"),3,36);
    std::vector<int> selected;
    for(size_t i=0;i<current.accounts.size();i++) if(current.accounts[i].enabled) selected.push_back(static_cast<int>(i));
    homePage=std::clamp(homePage,0,std::max(0,(static_cast<int>(selected.size())-1)/5));
    visible.fill(-1);
    if(selected.size()>5) { button(root,466,10,42,"<",15,36); button(root,514,10,42,">",16,36); }
    int count=std::min(5,static_cast<int>(selected.size())-homePage*5);
    bool homeCredits=false,lowerCredits=false;
    for(int slot=0;slot<count;slot++) if(hasCreditInfo(current.accounts[selected[homePage*5+slot]])) {
        homeCredits=true;
        if(slot>=3) lowerCredits=true;
    }
    if(count==0) {
        auto* p=box(root,20,72,760,360,PANEL,BORDER,8);
        label(p,32,48,680,current.connected?tr("나만의 구독 모니터를 시작하세요"):tr("Orca 연결을 기다리고 있습니다"),&font_ko20);
        label(p,32,104,680,current.connected?tr("Orca에서 표시할 계정을 선택하세요."):tr("Orca 실행 상태를 확인하거나 BLE로 새로 연결하세요."),&font_ko16,MUTED);
        label(p,32,149,680,"Codex · Cursor · Copilot · Claude · Grok",&font_ko16,GREEN);
        label(p,32,201,680,tr("Orca 사용자는 기존 로그인과 사용량을 그대로 연결할 수 있습니다."),&font_ko14,MUTED);
        button(p,32,264,200,tr("BLE 연결 시작"),17);
        button(p,248,264,200,tr("계정 선택"),14);
    }
    for(int slot=0;slot<count;slot++) {
        int i=selected[homePage*5+slot]; visible[slot]=i;
        if(count==5) {
            if(homeCredits) {
                // Reserve expiry rows while preserving 108px characters and
                // 51px meters. Header and footer retain their own hit areas.
                const int topH=lowerCredits?188:206,lowerY=lowerCredits?254:276,lowerH=454-lowerY;
                if(slot<3) card(slot,i,20+slot*257,62,slot==2?246:245,topH);
                else card(slot,i,20+(slot-3)*386,lowerY,374,lowerH);
            } else if(slot<3) card(slot,i,20+slot*257,72,slot==2?246:245,170);
            else card(slot,i,20+(slot-3)*386,254,374,200);
        } else if(count==4) {
            const int y=slot<2?(homeCredits?62:72):254;
            card(slot,i,20+(slot%2)*386,y,374,slot<2?(homeCredits?188:170):200);
        }
        else { int w=(760-(count-1)*12)/count; card(slot,i,20+slot*(w+12),72,w,360); }
    }
    createFooter(); updateCards();
}
static void enableDetailScroll(lv_obj_t* viewport) {
    lv_obj_add_flag(viewport,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(viewport,LV_DIR_VER);
    lv_obj_set_scrollbar_mode(viewport,LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_style_bg_color(viewport,color(MUTED),LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(viewport,LV_OPA_70,LV_PART_SCROLLBAR);
    lv_obj_set_style_width(viewport,4,LV_PART_SCROLLBAR);
}
static void showTicketList(lv_obj_t* panel,const Account& account,int scroll) {
    label(panel,260,220,465,creditHeading(account).c_str(),&font_ko16);
    if(account.resetCredits.empty()) return;
    detailTickets=box(panel,260,246,474,88,PANEL);
    enableDetailScroll(detailTickets);
    const auto now=std::time(nullptr);
    const auto credits=orderedCredits(account);
    int row=0;
    for(const auto& credit:credits) {
        const double seconds=creditSeconds(credit,now);
        const int minutes=seconds<0?0:static_cast<int>(seconds/60);
        const auto remaining=seconds<0?std::string(tr("만료 시각 없음")):
            std::to_string(minutes/1440)+"d "+std::to_string(minutes/60%24)+"h "+std::to_string(minutes%60)+"m";
        const auto title=credit.count==1?"Ticket "+std::to_string(row+1):std::to_string(credit.count)+" ea · Next";
        label(detailTickets,0,row*28,148,title.c_str(),&font_ko16);
        label(detailTickets,154,row*28,302,remaining.c_str(),&font_ko16,countdownColor(seconds/60,14*1440));
        ++row;
    }
    lv_obj_update_layout(detailTickets);
    if(scroll>0) lv_obj_scroll_to_y(detailTickets,static_cast<lv_coord_t>(scroll),LV_ANIM_OFF);
}
void showDetail(int i) {
    if(i<0||static_cast<size_t>(i)>=current.accounts.size()) return;
    const int limitsScroll=(page==i&&detailLimits)?lv_obj_get_scroll_y(detailLimits):0;
    const int ticketsScroll=(page==i&&detailTickets)?lv_obj_get_scroll_y(detailTickets):0;
    page=i; newPage(); const auto& a=current.accounts[i];
    back=button(root,20,12,100,tr("뒤로"),1); label(root,140,22,500,a.title.c_str(),&font_ko20);
    button(root,680,12,100,tr("새로고침"),2);
    auto* panel=box(root,20,80,760,374,PANEL,BORDER,8);
    label(panel,20,17,720,a.profile.c_str(),&font_ko20);
    label(panel,20,51,230,tr(a.plan.c_str()),&font_ko14,MUTED);
    auto* img=lv_img_create(panel); lv_img_set_src(img,sprite(i,a,current.connected));
    lv_img_set_zoom(img,512);
    trackCharacter(img,i,54,112); animateCharacters();
    const bool showTickets=hasCreditInfo(a)||(a.provider==Provider::Codex&&current.connected);
    const int limitsHeight=showTickets?141:249;
    detailLimits=box(panel,260,74,474,limitsHeight,PANEL);
    int y=0;
    for(int j=0;j<a.poolCount;j++) {
        auto m=meter(detailLimits,0,y,465,66,a.pools[j],i);
        setMeter(m,a.pools[j],i,current.connected&&a.state!=SourceState::Unknown);
        y+=66+METER_GAP;
        const char* status=!current.connected?tr("연결 대기"):a.state==SourceState::Unknown?tr("확인 불가"):
            a.pools[j].remaining==-2?tr("무제한 · 비율 계산 없음"):a.pools[j].remaining==-1?tr("잔여량 확인 불가"):nullptr;
        if(status) {
            label(detailLimits,6,y,450,status,&font_ko14,RESET);
            y+=font_ko14.line_height+METER_GAP;
        }
    }
    if(y-METER_GAP>limitsHeight) {
        enableDetailScroll(detailLimits);
        label(panel,260,51,465,formatted("%d개 한도 · 막대 영역을 위아래로 스크롤",a.poolCount).c_str(),&font_ko14,MUTED);
    }
    if(hasCreditInfo(a)) showTicketList(panel,a,ticketsScroll);
    else if(showTickets)
        label(panel,260,220,465,("Reset Tickets · "+std::string(tr("미확인"))).c_str(),&font_ko16);
    std::array<Meter,2> plan{planBar(panel),planBar(panel)};
    if(!updatePlanBars(plan,a,20,342,705,260)) label(panel,260,342,465,note(i).c_str(),&font_ko16,RESET);
    lv_obj_update_layout(detailLimits);
    if(limitsScroll>0) lv_obj_scroll_to_y(detailLimits,static_cast<lv_coord_t>(limitsScroll),LV_ANIM_OFF);
    createFooter(); footerText();
}
void showSettings(bool keepDraft) {
    if(!keepDraft) {if(onEditing)onEditing();draft=committed;}
    page=-2; newPage();
    label(root,20,22,540,tr("설정"),&font_ko20); button(root,630,12,150,tr("계정 관리"),14);
    button(root,490,12,128,tr("BLE 연결"),17);
    auto* panel=box(root,20,80,760,300,PANEL,BORDER,8);
    label(panel,20,22,220,tr("데이터 갱신 주기"),&font_ko16);
    intervalLabel=label(panel,354,23,130,"",&font_ko20);
    button(panel,280,12,60,"−",6); button(panel,480,12,60,"+",7);
    label(panel,20,92,220,tr("화면 밝기"),&font_ko16);
    brightnessLabel=label(panel,354,93,130,"",&font_ko20);
    button(panel,280,82,60,"−",8); button(panel,480,82,60,"+",9);
    label(panel,558,3,180,tr("언어"),&font_ko14);
    languagePicker(panel,550,30,190,42,draft.language,22);
    button(panel,550,84,190,tr("화면 끄기 예약"),23);
    auto check=[panel](int x,int y,const char* text,bool value,int id) {
        auto* cb=lv_checkbox_create(panel); lv_obj_set_pos(cb,static_cast<lv_coord_t>(x),static_cast<lv_coord_t>(y)); lv_checkbox_set_text(cb,text);
        lv_obj_set_style_text_font(cb,&font_ko16,0); lv_obj_set_style_text_color(cb,color(TEXT),0);
        lv_obj_set_style_pad_all(cb,12,0); lv_obj_set_size(cb,345,48);
        if(value) lv_obj_add_state(cb,LV_STATE_CHECKED);
        lv_obj_add_event_cb(cb,action,LV_EVENT_VALUE_CHANGED,reinterpret_cast<void*>(static_cast<intptr_t>(id)));
    };
    check(20,146,tr("리셋까지 남은 시간 표시"),draft.showReset,10);
    check(390,146,tr("마지막 갱신 시각 표시"),draft.showUpdated,11);
    settingsLabels();
    cancel=button(root,548,408,108,tr("취소"),5); save=button(root,672,408,108,tr("저장"),4);
    label(root,20,422,510,tr("저장한 설정은 연결된 Orca와 동기화됩니다."),&font_ko14,MUTED);
}
void showScreenSchedule() {
    page=-7;newPage();
    label(root,20,22,440,tr("화면 끄기 예약"),&font_ko20);
    button(root,490,12,290,tr("휴대폰 감지"),33);
    auto* panel=box(root,20,80,760,300,PANEL,BORDER,8);
    auto* enabled=lv_checkbox_create(panel);lv_obj_set_pos(enabled,20,12);
    lv_checkbox_set_text(enabled,tr("예약 사용"));lv_obj_set_style_text_font(enabled,&font_ko16,0);
    lv_obj_set_style_text_color(enabled,color(TEXT),0);lv_obj_set_style_pad_all(enabled,12,0);
    if(draft.sleepEnabled)lv_obj_add_state(enabled,LV_STATE_CHECKED);
    lv_obj_add_event_cb(enabled,action,LV_EVENT_VALUE_CHANGED,reinterpret_cast<void*>(25));
    for(int row=0;row<2;row++) {
        const int minute=row?draft.sleepEndMinute:draft.sleepStartMinute;
        label(panel,20,83+row*68,240,tr(row?"켜는 시각":"끄는 시각"),&font_ko16);
        char time[8];std::snprintf(time,sizeof(time),"%02d:%02d",minute/60,minute%60);
        button(panel,354,72+row*68,130,time,30+row);
        button(panel,280,72+row*68,60,"−",26+row*2);button(panel,480,72+row*68,60,"+",27+row*2);
    }
    label(panel,20,216,720,tr("PC 현지 시각 기준 · BLE 연결과 수신은 유지됩니다."),&font_ko14,MUTED);
    label(panel,20,250,720,tr("화면을 터치하면 5분 동안 켜집니다."),&font_ko14,MUTED);
    button(root,20,408,140,tr("뒤로"),24);
    cancel=button(root,548,408,108,tr("취소"),5);save=button(root,672,408,108,tr("저장"),4);
}
void showPresenceSettings() {showPhonePairingWait();}
void setDisplayAwake(bool awake) {
    if(displayAwake==awake)return;
    displayAwake=awake;
    if(characterTimer) {if(awake&&characterCount)lv_timer_resume(characterTimer);else lv_timer_pause(characterTimer);}
    if(awake)animateCharacters();
}
const Settings& settings() { return committed; }
void setSettings(const Settings& value) {
    bool languageChanged=committed.language!=value.language;
    committed=value;
    if(page==-1) {if(languageChanged)showHome();else updateCards();}
}
void setCommitCallback(CommitCallback callback) { onCommit=callback; }
void setLanguageCallback(LanguageCallback callback) { onLanguage=callback; }
void setRefreshCallback(ActionCallback callback) { onRefresh=callback; }
void setEditingCallback(ActionCallback callback) { onEditing=callback; }
void notify(const char* message) {feedback=message;feedbackAt=lv_tick_get();footerText();}
void setPairingCallbacks(ActionCallback start, PairingCallback confirm, ActionCallback forget) { onPairingStart=start; onPairingConfirm=confirm; onPairingForget=forget; }
void showPairingWait() {
    page=-4; newPage();
    label(root,40,36,720,tr("Orca와 연결"),&font_ko20);
    auto* panel=box(root,40,92,720,280,PANEL,BORDER,8);
    label(panel,32,38,656,tr("Orca 설정에서 디스플레이를 찾아 선택하세요."),&font_ko20);
    label(panel,32,98,656,tr("이름: Quotamon · 연결 허용 시간: 2분"),&font_ko16,GREEN);
    label(panel,32,150,656,tr("두 화면의 6자리 번호가 일치할 때만 승인하세요."),&font_ko16,MUTED);
    back=button(root,40,404,120,tr("뒤로"),pairedTrial?44:1);
    if(pairedTrial)button(root,180,404,280,tr(pairedPresenceMode?"휴대폰 감지":"휴대폰 등록 시험"),40);
    button(root,560,404,200,tr("페어링 초기화"),20);
}
void showPairing(uint32_t passkey) {
    page=-5; newPage();
    label(root,40,32,720,tr(phonePairingScreen?"휴대폰과 같은 번호인가요?":"Orca와 같은 번호인가요?"),&font_ko20);
    auto* panel=box(root,40,92,720,252,PANEL,BORDER,8);
    char digits[8]; std::snprintf(digits,sizeof(digits),"%06u",static_cast<unsigned>(passkey%1000000));
    auto* pin=label(panel,32,52,656,digits,&font_pixel40,GREEN); lv_obj_set_style_text_align(pin,LV_TEXT_ALIGN_CENTER,0);
    label(panel,32,134,656,tr(phonePairingScreen?"휴대폰과 이 화면에서 각각 승인하세요.":"Orca와 이 화면에서 각각 승인해야 연결됩니다."),&font_ko16,MUTED);
    label(panel,32,178,656,tr("요청하지 않은 연결이거나 번호가 다르면 거절하세요."),&font_ko14,MUTED);
    button(root,40,380,344,tr("다름 · 거절"),19); button(root,416,380,344,tr("일치 · 승인"),18);
}
void setPairedTrialCallbacks(ActionCallback startPhone,ActionCallback forgetPhone,ActionCallback cancelPairing) {
    pairedTrial=true;onPhonePairingStart=startPhone;onPhonePairingForget=forgetPhone;onPairingCancel=cancelPairing;
}
void showPhonePairingWait() {
    phonePairingScreen=true;page=-4;newPage();
    label(root,40,28,720,tr(pairedPresenceMode?"휴대폰 감지":"휴대폰 등록 시험"),&font_ko20);
    auto* panel=box(root,40,80,720,300,PANEL,BORDER,8);
    if(pairedPresenceMode) {
        label(panel,24,14,672,tr("휴대폰 Bluetooth 설정에서 Quotamon을 선택하세요."),&font_ko16);
        label(panel,24,56,672,tr("HID 입력 장치로 등록하며 자동 입력은 보내지 않습니다."),&font_ko14,MUTED);
        pairedPresenceCheck=lv_checkbox_create(panel);
        lv_obj_set_pos(pairedPresenceCheck,24,102);lv_checkbox_set_text(pairedPresenceCheck,tr("휴대폰 감지 사용"));
        lv_obj_set_style_text_font(pairedPresenceCheck,&font_ko16,0);
        lv_obj_set_style_text_color(pairedPresenceCheck,color(TEXT),0);
        lv_obj_set_style_text_color(pairedPresenceCheck,color(MUTED),LV_STATE_DISABLED);
        lv_obj_add_event_cb(pairedPresenceCheck,action,LV_EVENT_VALUE_CHANGED,reinterpret_cast<void*>(45));
        label(panel,24,147,672,tr("연결 해제 후 60초 뒤 화면 끄기 · 복귀 시 켜기"),&font_ko16);
        label(panel,24,187,672,tr("예약 우선 · 꺼진 화면 터치 시 5분 켜기"),&font_ko14,MUTED);
        pairedTrialLabel=label(panel,24,232,672,"",&font_ko16,GREEN);
        updatePairedPresence(pairedPresenceStatus);
    } else {
    label(panel,24,24,672,tr("휴대폰 Bluetooth 설정에서 Quotamon을 선택하세요."),&font_ko16);
    label(panel,24,72,672,tr("두 화면의 6자리 번호가 일치할 때만 승인하세요."),&font_ko16,MUTED);
    label(panel,24,120,672,tr("HID 입력 장치로 등록하며 자동 입력은 보내지 않습니다."),&font_ko16);
    label(panel,24,168,672,tr("시험 중에는 휴대폰 감지로 화면을 끄지 않습니다."),&font_ko16,AMBER);
    pairedTrialLabel=label(panel,24,222,672,"",&font_ko16,GREEN);
    updatePairedTrial(trialAvailable,trialBonded,trialConnected);
    }
    button(root,40,404,120,tr("뒤로"),44);
    button(root,190,404,280,tr(pairedPresenceMode?"휴대폰 등록":"휴대폰 등록 시험"),40);
    button(root,500,404,260,tr("휴대폰 페어링 삭제"),41);
}
void showPhonePairing(uint32_t passkey) {phonePairingScreen=true;showPairing(passkey);}
void updatePairedTrial(bool available,bool bonded,bool connected) {
    trialAvailable=available;trialBonded=bonded;trialConnected=connected;
    if(pairedTrialLabel)lv_label_set_text(pairedTrialLabel,tr(!available?"Bluetooth 오류":connected?"휴대폰 연결됨":bonded?"휴대폰 등록됨 · 연결 대기":"휴대폰 미등록 · 등록 버튼을 누르세요."));
}
void setPairedPresenceControl(PairingCallback callback) {pairedPresenceMode=true;onPairedPresenceChanged=callback;}
void updatePairedPresence(const PairedPresenceStatus& status) {
    pairedPresenceStatus=status;trialAvailable=status.available;trialBonded=status.bonded;trialConnected=status.connected;
    if(pairedPresenceCheck) {
        if(status.enabled)lv_obj_add_state(pairedPresenceCheck,LV_STATE_CHECKED);else lv_obj_clear_state(pairedPresenceCheck,LV_STATE_CHECKED);
        if(status.bonded)lv_obj_clear_state(pairedPresenceCheck,LV_STATE_DISABLED);else lv_obj_add_state(pairedPresenceCheck,LV_STATE_DISABLED);
    }
    if(!pairedTrialLabel)return;
    lv_obj_set_style_text_color(pairedTrialLabel,color(status.state==PairedPresenceState::Connected?GREEN:
        status.state==PairedPresenceState::Unavailable?RED:
        status.state==PairedPresenceState::DisconnectedGrace||status.state==PairedPresenceState::Absent?AMBER:MUTED),0);
    const char* key="Bluetooth 오류";
    switch(status.state) {
        case PairedPresenceState::Disabled:key="휴대폰 감지 꺼짐";break;
        case PairedPresenceState::Unpaired:key="휴대폰 미등록 · 등록 버튼을 누르세요.";break;
        case PairedPresenceState::Pairing:key="휴대폰 등록 중";break;
        case PairedPresenceState::Connected:key="휴대폰 연결됨";break;
        case PairedPresenceState::Absent:key="휴대폰 부재 · 화면 끄기";break;
        case PairedPresenceState::DisconnectedGrace: {
            char text[256];std::snprintf(text,sizeof(text),tr("재연결 대기 · %d초 후 화면 끄기"),status.graceRemainingSeconds);
            lv_label_set_text(pairedTrialLabel,text);return;
        }
        default:break;
    }
    lv_label_set_text(pairedTrialLabel,tr(key));
}
void showAccounts() {
    if(onEditing)onEditing();
    page=-3; draft=committed; newPage(); accountDraft.clear(); accountDraftIds.clear();
    label(root,20,22,760,tr("표시할 구독 계정 선택"),&font_ko20);
    auto* panel=box(root,20,80,760,300,PANEL,BORDER,8);
    lv_obj_add_flag(panel,LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_scroll_dir(panel,LV_DIR_VER);
    if(current.accounts.empty()) label(panel,20,30,710,tr("Orca 설정에서 먼저 계정을 선택하세요."),&font_ko16,MUTED);
    for(size_t i=0;i<current.accounts.size();i++) {
        const auto& a=current.accounts[i]; accountDraft.push_back(a.enabled); accountDraftIds.push_back(a.id);
        auto* cb=lv_checkbox_create(panel); lv_obj_set_pos(cb,20,static_cast<lv_coord_t>(12+i*56));
        lv_checkbox_set_text(cb,(a.title+" · "+a.plan).c_str()); lv_obj_set_size(cb,710,48);
        lv_obj_set_style_text_font(cb,&font_ko16,0); lv_obj_set_style_text_color(cb,color(TEXT),0); lv_obj_set_style_pad_all(cb,10,0);
        if(a.enabled) lv_obj_add_state(cb,LV_STATE_CHECKED);
        lv_obj_add_event_cb(cb,action,LV_EVENT_VALUE_CHANGED,reinterpret_cast<void*>(static_cast<intptr_t>(200+i)));
    }
    cancel=button(root,548,408,108,tr("취소"),5); save=button(root,672,408,108,tr("저장"),4);
    label(root,20,422,510,tr("표시 순서와 계정 이름은 Orca 설정에서 변경합니다."),&font_ko14,MUTED);
}
int selectedAccount() { return page; }
int refreshRequests() { return refreshCount; }
lv_obj_t* cardObject(int i) { return i>=0&&i<5?cards[i].obj:nullptr; }
lv_obj_t* homeButton() { return back; }
lv_obj_t* saveButton() { return save; }
lv_obj_t* cancelButton() { return cancel; }
Snapshot demo() {
    Snapshot s; s.accounts.resize(5);
    s.refreshed="14:33:00";
    s.accounts[0]={"Codex / Orca","Orca 시스템 기본값","Business Premium",{{{"5H",72,"2h 18m"},{"WEEKLY",54,"3d 4h"}}}};
    s.accounts[1]={"Codex / Personal","Personal","Plus",{{{"5H",38,"1h 40m"},{"WEEKLY",18,"2d 8h"}}}};
    s.accounts[2]={"Codex / Team","Team","Business standard",{{{"5H",9,"46m"},{"WEEKLY",61,"4d 2h"}}}};
    s.accounts[3]={"Cursor / Ultra","개인 계정","Ultra",{{{"Cursor Models",82,"17d 0h"},{"Other Models",47,"17d 0h"}}}};
    s.accounts[4]={"Copilot / Business","회사 제공 계정","Business",{{{"MONTHLY",100,"16d 0h"},{"",-1,""}}}};
    s.accounts[4].poolCount=1;
    s.accounts[4].monthlyLimit=6500; // Illustrative fixture, never a production entitlement default.
    s.accounts[3].provider=Provider::Cursor;
    s.accounts[4].provider=Provider::Copilot; s.accounts[4].hasAmounts=true; s.accounts[4].hasSession=true;
    for(size_t i=0;i<s.accounts.size();i++) s.accounts[i].id="demo-"+std::to_string(i);
    return s;
}
}
