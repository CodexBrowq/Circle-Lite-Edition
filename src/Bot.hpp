#pragma once

namespace circle::bot {

enum class State {
    Idle,
    Recording,
    Playing,
};

void update();
void updateInput();

void startRecording(int slot);
void stopRecording();
void startPlayback(int slot);
void stopPlayback();
void clearSlot(int slot);
void selectSlot(int slot);

bool saveMacro(int slot, const char* path);
bool loadMacro(int slot, const char* path);

int  getCurrentSlot();
int  getFrameCount(int slot);
State getState();

} // namespace circle::bot
