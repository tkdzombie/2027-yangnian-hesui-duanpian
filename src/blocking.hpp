#pragma once
// Film-coordinate tracks for the optional headphone mix. This header is
// shared by the camera recorder and the C++ sound synthesizer.
namespace blocking {
constexpr int fps=30;
constexpr int total=300*fps;
// 0 gold butterfly, 1..3 bells, 4..15 hooves, 16 ram, 17 tear,
// 18 clock, 19..30 original photographs, 31..74 firework origins.
constexpr int tracks=75;
// Twelve prints on the moving line of sight. Each index is also the
// authentic place in the source performance, at (id+.491)/2 seconds.
constexpr int memory[12]={0,13,20,27,45,69,114,153,179,212,267,329};
struct Direction {
    float x=0,y=0,z=0; // camera-space, +Z away from spectator
    float width=0,level=0; // screen radius and gain of the emitter
};
struct Pose{Direction sound[tracks];};
}

