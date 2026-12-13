#define INTERACTION_NO_OVERLAY
#include "free_camera_raw_input.h"
#include <cstdio>
#include <cstdlib>
int main(){
 auto check=[](bool value,const char* message){if(!value){std::puts(message);std::exit(1);}};
 using namespace FreeCameraInput;Clear();enabled=true;
 RAWINPUT input{};input.header.dwType=RIM_TYPEKEYBOARD;input.header.dwSize=offsetof(RAWINPUT,data)+sizeof(RAWKEYBOARD);input.data.keyboard.VKey='W';input.data.keyboard.Message=WM_KEYDOWN;
 check(ProcessRaw(input,sizeof(input),true,true,100),"keyboard packet rejected");check(keys['W']&&(input.data.keyboard.Flags&RI_KEY_BREAK)&&input.data.keyboard.Message==WM_KEYUP,"camera captures movement while game receives release");
 ProcessRaw(input,sizeof(input),true,true,101);check(!keys['W'],"release clears movement");
 input={};input.header.dwType=RIM_TYPEMOUSE;input.header.dwSize=sizeof(input);input.data.mouse.usButtonFlags=RI_MOUSE_RIGHT_BUTTON_DOWN;input.data.mouse.lLastX=12;input.data.mouse.lLastY=-4;
 check(ProcessRaw(input,sizeof(input),true,true,102)&&mouseX==12&&mouseY==-4&&input.data.mouse.lLastX==0&&input.data.mouse.usButtonFlags==0,"camera mouse captured before game input erased");
 check(!ProcessRaw(input,sizeof(RAWINPUTHEADER),true,true,103),"truncated packets must be rejected");
 Clear();hotkey='X';bool down=true;auto read=[&](int key){return SHORT(down&&(key=='X'||key=='W')?0x8000:0);};
 toggleRequests=0;Poll(read,true,200);check(toggleRequests==1&&keys['W'],"polling toggles shortcut and captures WASD without low-level hook");Poll(read,true,210);check(toggleRequests==1,"held shortcut repeats");down=false;Poll(read,true,220);down=true;Poll(read,true,230);check(toggleRequests==2,"released shortcut rearms");
 down=false;Poll(read,true,240);down=true;Poll(read,false,250);check(toggleRequests==2,"inactive window must not toggle");
 Clear();enabled=true;bool escapeDown=true;auto escapeRead=[&](int key){return SHORT(escapeDown&&key==VK_ESCAPE?0x8000:0);};Poll(escapeRead,true,300);check(escapeRequested.exchange(false),"Escape closes enabled camera");Poll(escapeRead,true,310);check(!escapeRequested,"held Escape does not repeat");escapeDown=false;Poll(escapeRead,true,320);escapeDown=true;enabled=false;Poll(escapeRead,true,330);check(!escapeRequested,"Escape does not enable inactive camera");
 Clear();toggleRequests=0;
 const auto rawShortcut=[&](bool down,bool own,ULONGLONG time){
  RAWINPUT event{};
  event.header.dwType=RIM_TYPEKEYBOARD;
  event.header.dwSize=offsetof(RAWINPUT,data)+sizeof(RAWKEYBOARD);
  event.data.keyboard.VKey='X';
  event.data.keyboard.Flags=down?0:RI_KEY_BREAK;
  event.data.keyboard.Message=down?WM_KEYDOWN:WM_KEYUP;
  return ProcessRaw(event,sizeof(event),own,false,time)&&event.data.keyboard.Message==WM_KEYUP;
 };
 const auto released=[](int){return SHORT(0);};
 check(rawShortcut(true,true,400)&&toggleRequests==1,"a raw-only shortcut toggles and is suppressed in the game");
 Poll(released,true,410);
 rawShortcut(true,true,415);
 check(toggleRequests==1,"polling cannot release and double-count a current raw press");
 rawShortcut(false,true,420);
 rawShortcut(true,false,425);
 rawShortcut(true,true,430);
 check(toggleRequests==1,"a key first pressed outside gameplay cannot toggle on repeat");
 rawShortcut(false,true,435);
 down=true;
 Poll(read,true,500);
 check(toggleRequests==2,"the polling fallback rearms after raw input ends");
 down=false;
 Poll(read,true,510);
 rawShortcut(true,true,520);
 rawShortcut(false,true,525);
 check(toggleRequests==2,"late raw delivery does not duplicate a completed polling press");
 rawShortcut(true,true,530);
 check(toggleRequests==3,"a subsequent raw press still toggles");
 rawShortcut(false,true,540);
 auto digitRead=[](int key){return SHORT(key=='2'?0x8000:0);};enabled=true;check(PresetDown(1,digitRead),"camera accepts top-row animation number");keys[VK_NUMPAD3]=true;check(PresetDown(2,[](int){return SHORT(0);}),"camera accepts captured keypad input despite game suppression");enabled=false;check(!PresetDown(1,digitRead),"top-row shortcut stays camera-specific");
 Clear();hotkey=VK_F9;
 for(int imeKey:{0x15,0x19,0xE5,0xF0,0xF2,0xF3,0xF4,VK_NUMLOCK,VK_CAPITAL,VK_LSHIFT,VK_RCONTROL})keys[imeKey]=true;
 check(AllReleased(),"latched JIS/IME/toggle/modifier keys must not trap free camera exit suppression");
 keys['W']=true;check(!AllReleased(),"held camera movement key keeps release guard active");
 keys['W']=false;keys[VK_F9]=true;check(!AllReleased(),"held camera hotkey keeps release guard active");
 keys[VK_F9]=false;check(AllReleased(),"releasing camera keys unlocks input suppression");
 // No-Numpad Mode tests: suppress top-row 0-9 outside Building Mode and remap to EAI shortcuts.
 Clear();enabled=false;noNumpadMode=true;inBuildingMode=false;textInputFocused=false;
 {
  RAWINPUT d0{};d0.header.dwType=RIM_TYPEKEYBOARD;d0.header.dwSize=offsetof(RAWINPUT,data)+sizeof(RAWKEYBOARD);d0.data.keyboard.VKey='0';d0.data.keyboard.Message=WM_KEYDOWN;
  check(ProcessRaw(d0,sizeof(d0),true,false,600),"no-numpad 0 packet accepted");
  check(keys['0']&&(d0.data.keyboard.Flags&RI_KEY_BREAK)&&d0.data.keyboard.Message==WM_KEYUP,"no-numpad blocks top-row 0 from game while capturing for EAI");
  RAWINPUT d3{};d3.header.dwType=RIM_TYPEKEYBOARD;d3.header.dwSize=offsetof(RAWINPUT,data)+sizeof(RAWKEYBOARD);d3.data.keyboard.VKey='3';d3.data.keyboard.Message=WM_KEYDOWN;
  check(ProcessRaw(d3,sizeof(d3),true,false,601),"no-numpad 3 packet accepted");
  check(keys['3']&&(d3.data.keyboard.Flags&RI_KEY_BREAK)&&d3.data.keyboard.Message==WM_KEYUP,"no-numpad blocks top-row 3 from game");
  check(PresetDown(2,[](int){return SHORT(0);}),"no-numpad maps top-row 3 to EAI preset 3");
  RAWINPUT wKey{};wKey.header.dwType=RIM_TYPEKEYBOARD;wKey.header.dwSize=offsetof(RAWINPUT,data)+sizeof(RAWKEYBOARD);wKey.data.keyboard.VKey='W';wKey.data.keyboard.Message=WM_KEYDOWN;
  check(ProcessRaw(wKey,sizeof(wKey),true,false,602)&&!(wKey.data.keyboard.Flags&RI_KEY_BREAK)&&wKey.data.keyboard.Message==WM_KEYDOWN,"no-numpad does not block non-digit keys");
  // Enter Building Mode: top-row 0-9 must pass through to the game and not trigger EAI presets.
  Clear();inBuildingMode=true;
  RAWINPUT b3{};b3.header.dwType=RIM_TYPEKEYBOARD;b3.header.dwSize=offsetof(RAWINPUT,data)+sizeof(RAWKEYBOARD);b3.data.keyboard.VKey='3';b3.data.keyboard.Message=WM_KEYDOWN;
  check(ProcessRaw(b3,sizeof(b3),true,false,610)&&!(b3.data.keyboard.Flags&RI_KEY_BREAK)&&b3.data.keyboard.Message==WM_KEYDOWN,"building mode restores top-row 0-9 to game");
  check(!PresetDown(2,[](int key){return SHORT(key=='3'?0x8000:0);}),"building mode disables top-row EAI preset trigger");
  check(PresetDown(2,[](int key){return SHORT(key==VK_NUMPAD3?0x8000:0);}),"physical numpad still works in building mode");
  // Text input focused: top-row 0-9 must pass through.
  Clear();inBuildingMode=false;textInputFocused=true;
  RAWINPUT t1{};t1.header.dwType=RIM_TYPEKEYBOARD;t1.header.dwSize=offsetof(RAWINPUT,data)+sizeof(RAWKEYBOARD);t1.data.keyboard.VKey='1';t1.data.keyboard.Message=WM_KEYDOWN;
  check(ProcessRaw(t1,sizeof(t1),true,false,620)&&!(t1.data.keyboard.Flags&RI_KEY_BREAK)&&t1.data.keyboard.Message==WM_KEYDOWN,"focused text input restores top-row digits");
  noNumpadMode=false;inBuildingMode=false;textInputFocused=false;
 }
 std::puts("PASS: raw keyboard/mouse suppression, bounds, independent shortcut polling, no-numpad mode");
}
