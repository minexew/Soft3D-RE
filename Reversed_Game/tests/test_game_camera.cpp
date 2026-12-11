#include "game/CameraController.hpp"
#include "game/Triggers.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

#define CHECK(condition) Check((condition), __LINE__)

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

void CheckVec(const soft3d::Vec3& actual, const soft3d::Vec3& expected, int line)
{
    Check(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z, line);
}

#define CHECK_VEC(actual, ...) CheckVec((actual), soft3d::Vec3 __VA_ARGS__, __LINE__)

struct ControllerFixture {
    ControllerFixture()
        : controls(configuration)
    {
        spot.SetPosition({0x10000, 0x20000, 0x30000});
        controller.SetServices(&camera, nullptr, &controls, &input, &randomState);
        controller.Bind(&spot, true);
    }

    soft3d::Renderer renderer{320, 240};
    soft3d::Camera camera{320, 240, &renderer};
    soft3d::DummySpot spot;
    soft3d::Input input;
    soft3d::GameConfiguration configuration;
    soft3d::ControlMap controls;
    uint32_t randomState = 0;
    game::CameraController controller;
};

void TestFixedAndFollowModes()
{
    ControllerFixture fixture;
    auto& controller = fixture.controller;
    controller.SetMode(game::CameraController::FixedMode, {0x10000, 0x20000, 0x30000},
                       {0, 0, soft3d::fixedOne}, 0, nullptr, 0, false, 0);
    CHECK_VEC(controller.GetPosition(), {0x10000, 0x20000, 0x30000});
    CHECK_VEC(controller.GetTarget(), {0x10000, 0x20000, 0x40000});
    CHECK(!controller.IsBound());
    controller.Update();
    CHECK_VEC(fixture.camera.GetPosition(), {0x10000, 0x20000, 0x30000});
    controller.Update();
    CHECK_VEC(controller.GetDesiredPosition(), {0x10000, 0x20000, 0x30000});

    soft3d::DummySpot otherSpot;
    otherSpot.SetPosition({0x70000, 0x80000, 0x90000});
    controller.Bind(&otherSpot, false);
    CHECK_VEC(controller.GetDesiredPosition(), {0x70000, 0x80000, 0x90000});
    CHECK_VEC(controller.GetTarget(), {0x70000, 0x80000, 0x90000});
    CHECK(!controller.IsBound());
    controller.Bind(&otherSpot, true);
    CHECK(controller.IsBound());
    CHECK_VEC(controller.GetTarget(), {0x70000, 0x80000, 0x90000});
    controller.Bind(&fixture.spot, false);

    controller.SetMode(game::CameraController::FixedMode, {0x20000, 0, 0},
                       {0, 0, soft3d::fixedOne}, 0, nullptr, 0, true, 0);
    controller.Update();
    CHECK(controller.GetPosition().x == 0x10000 + 6553);
    controller.SetInstant(true);
    controller.SetMode(game::CameraController::FixedMode, {0x30000, 0, 0},
                       {0, 0, soft3d::fixedOne}, 0, nullptr, 0, true, 0);
    CHECK_VEC(controller.GetPosition(), {0x30000, 0, 0});
    controller.SetInstant(false);

    controller.SetMode(game::CameraController::FrontFollow, {}, {0, 0, soft3d::fixedOne},
                       0x40000, nullptr, 0, false, 0);
    CHECK_VEC(controller.GetDesiredPosition(), {0x10000, 0x20000, -0x10000});
    CHECK_VEC(controller.GetDesiredTarget(), {0x10000, 0x40000, 0x30000});
    controller.Update();
    CHECK(controller.GetMode() == game::CameraController::FrontFollow);

    controller.SetMode(game::CameraController::OrbitFollow, {}, {0, 0, soft3d::fixedOne},
                       0x40000, nullptr, 0, false, 0);
    CHECK(controller.GetFollowDistance() == 0x40000);
    controller.Update();
    CHECK(controller.GetMode() == game::CameraController::OrbitFollow);

    controller.SetMode(game::CameraController::OffsetFollow, {1, 2, 3}, {0, 0, soft3d::fixedOne},
                       0x20000, nullptr, 0, false, 0);
    CHECK_VEC(controller.GetDesiredPosition(), {1, 2, 3});
    controller.Update();
    controller.Update();
    CHECK_VEC(controller.GetDesiredPosition(), {1, 2, 3});

    controller.SetMode(game::CameraController::SideFollow, {}, {0, 0, 0},
                       0x40000, nullptr, 0, false, 0);
    CHECK_VEC(controller.GetDesiredPosition(), {0x50000, 0x20000, 0x30000});
    controller.SetCollisionEnabled(false);
    controller.Update();
    CHECK_VEC(controller.GetDesiredPosition(), {0x50000, 0x20000, 0x30000});
    soft3d::Bsp emptyBsp(static_cast<soft3d::Renderer*>(nullptr), nullptr);
    controller.SetServices(&fixture.camera, &emptyBsp, &fixture.controls, &fixture.input,
                           &fixture.randomState);
    controller.SetCollisionEnabled(true);
    controller.Update();
    CHECK_VEC(controller.GetDesiredPosition(), {-0x30000, 0x40000, 0x30000});

    controller.SetDirectFollow(true, 0x8000);
    CHECK(controller.IsDirectFollow());
    controller.Shake(1, 0x10000);
    controller.Update();
    CHECK(controller.GetShakeFrames() == 0);

    ControllerFixture reset;
    reset.controller.Reset();
    CHECK(!reset.controller.IsBound());
    CHECK(reset.controller.GetPosition().x < reset.spot.GetPosition().x);
    reset.controller.Update();
    CHECK(reset.controller.GetDesiredPosition().x < reset.spot.GetPosition().x);

    ControllerFixture held;
    held.controller.SetMode(game::CameraController::FixedMode, {}, {0, 0, soft3d::fixedOne},
                            0, nullptr, 0, false, 0);
    held.input.KeyDown(soft3d::Key::Up);
    held.input.Update();
    held.controller.Update();
    CHECK(held.controller.IsInputCancelled());
    held.input.KeyUp(soft3d::Key::Up);
    held.controller.Update();
    CHECK(!held.controller.IsInputCancelled());
    held.controller.SetFrozen(true);
    held.controller.SetFrozen(false);
    held.controller.SetMode(game::CameraController::FixedMode, {}, {0, 0, soft3d::fixedOne},
                            0, nullptr, 0, false, 0);
    CHECK(!held.controller.IsInputCancelled());
}

void TestFirstPersonAndFreeLook()
{
    ControllerFixture left;
    left.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, false,
                                   soft3d::fixedOne, soft3d::fixedOne);
    const soft3d::Vec3 leftPosition = left.controller.GetPosition();
    const soft3d::Vec3 leftTarget = left.controller.GetTarget();
    left.input.KeyDown(soft3d::Key::Left);
    left.controller.Update();
    CHECK(left.controller.GetTarget().x < leftTarget.x);
    CHECK(left.controller.GetTarget().y == leftTarget.y);
    CheckVec(left.controller.GetPosition(), leftPosition, __LINE__);

    ControllerFixture right;
    right.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, false,
                                    soft3d::fixedOne, soft3d::fixedOne);
    const soft3d::Vec3 rightTarget = right.controller.GetTarget();
    right.input.KeyDown(soft3d::Key::Right);
    right.controller.Update();
    CHECK(right.controller.GetTarget().x > rightTarget.x);

    ControllerFixture moved;
    CHECK(moved.controller.MoveCamera({0x80000, 0x80000, 0x80000},
                                     {0x80000, 0x80000, 0x90000}, 0x1000000));

    ControllerFixture locked;
    locked.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, true,
                                     0x9999, 0xcccc);
    locked.controller.Update();
    const soft3d::Vec3 lockedForward = soft3d::Normalize(soft3d::Subtract(
        locked.controller.GetTarget(), locked.controller.GetPosition()));
    locked.input.KeyDown(soft3d::Key::Up);
    locked.controller.Update();
    CheckVec(soft3d::Normalize(soft3d::Subtract(
        locked.controller.GetTarget(), locked.controller.GetPosition())), lockedForward, __LINE__);
    locked.input.ClearKey();
    locked.input.KeyDown(soft3d::Key::Right);
    locked.controller.Update();
    CHECK(locked.controller.GetTarget().x > locked.controller.GetPosition().x);

    ControllerFixture noVertical;
    noVertical.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, false,
                                         soft3d::fixedOne, 0);
    const soft3d::Vec3 verticalTarget = noVertical.controller.GetTarget();
    noVertical.input.KeyDown(soft3d::Key::Up);
    noVertical.controller.Update();
    CheckVec(noVertical.controller.GetTarget(), verticalTarget, __LINE__);

    ControllerFixture vertical;
    vertical.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, false,
                                       soft3d::fixedOne, soft3d::fixedOne);
    const soft3d::Vec3 enabledVerticalTarget = vertical.controller.GetTarget();
    vertical.input.KeyDown(soft3d::Key::Up);
    vertical.controller.Update();
    CHECK(vertical.controller.GetTarget().y > enabledVerticalTarget.y);

    ControllerFixture noHorizontal;
    noHorizontal.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, false,
                                           0, soft3d::fixedOne);
    const soft3d::Vec3 horizontalTarget = noHorizontal.controller.GetTarget();
    noHorizontal.input.KeyDown(soft3d::Key::Left);
    noHorizontal.controller.Update();
    CheckVec(noHorizontal.controller.GetTarget(), horizontalTarget, __LINE__);

    ControllerFixture horizontalLimit;
    horizontalLimit.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, false,
                                              0x1000, soft3d::fixedOne);
    horizontalLimit.input.KeyDown(soft3d::Key::Left);
    for (int frame = 0; frame < 64; ++frame) {
        horizontalLimit.controller.Update();
    }
    soft3d::Vec3 limitedFlat = soft3d::Subtract(
        horizontalLimit.controller.GetTarget(), horizontalLimit.controller.GetPosition());
    limitedFlat.y = 0;
    limitedFlat = soft3d::Normalize(limitedFlat);
    CHECK(limitedFlat.x >= -0x1000);

    ControllerFixture orbit;
    orbit.controller.SetFirstPerson({0, 0, soft3d::fixedOne}, false, false,
                                    0x9999, 0xcccc);
    orbit.controller.SetMode(game::CameraController::FreeLook, {}, {}, 0, nullptr, 0, false, 0);
    const soft3d::Vec3 orbitPosition = orbit.controller.GetPosition();
    orbit.input.KeyDown(soft3d::Key::Right);
    orbit.controller.Update();
    CheckVec(orbit.controller.GetTarget(), {0x10000, 0x40000, 0x30000}, __LINE__);
    CHECK(orbit.controller.GetPosition().x > orbitPosition.x);
    const soft3d::Vec3 spotForward = orbit.spot.GetForward();
    CHECK(spotForward.x != 0 || spotForward.z != 0);
    CheckVec(orbit.spot.GetRight(), soft3d::Cross(spotForward, {0, soft3d::fixedOne, 0}),
             __LINE__);
    CHECK(spotForward.y == 0);
}

void TestPathsAndShake()
{
    soft3d::CameraPathCollection paths;
    CHECK(paths.Append(soft3d::BezierCurve3(
        std::vector<soft3d::Vec3>{{0, 0, 0}, {0x100000, 0, 0}})));
    ControllerFixture fixture;
    auto& controller = fixture.controller;
    fixture.spot.SetPosition({0x100000, 0, 0});
    controller.SetMode(game::CameraController::Path, {}, {}, 0, &paths, 0x1e0000, false, 0);
    CHECK_VEC(controller.GetPosition(), {0, 0, 0});
    CHECK_VEC(controller.GetDesiredPosition(), {0, 0, 0});
    fixture.spot.SetPosition({});
    controller.Update();
    CHECK(controller.GetPathTime() == 136);
    CHECK(!controller.IsPathCompleted());
    for (int index = 1; index < 482; ++index) {
        controller.Update();
    }
    CHECK(controller.GetPathTime() == 0x10000);
    CHECK(controller.IsPathCompleted());

    controller.SetPathLoop(true);
    controller.SetMode(game::CameraController::Path, {}, {}, 0, &paths, 0x1e0000, false, 0);
    for (int index = 0; index < 482; ++index) {
        controller.Update();
    }
    CHECK(controller.GetPathTime() == 0);
    CHECK(controller.IsPathCompleted());

    controller.SetMode(game::CameraController::Path, {}, {}, 0x40000, &paths, 0, false, 0);
    CHECK(controller.GetFollowDistance() == 0x40000);
    controller.Update();
    CHECK(controller.GetPathSpeed() == 0);
    CHECK_VEC(controller.GetPosition(), {0, 0, 0});

    ControllerFixture shaken;
    shaken.spot.SetPosition({});
    shaken.controller.SetMode(game::CameraController::FixedMode, {}, {0, 0, soft3d::fixedOne},
                              0, nullptr, 0, false, 0);
    shaken.controller.Shake(1, 0x10000);
    shaken.controller.Update();
    CHECK_VEC(shaken.controller.GetTarget(), {-0x10000, -0x10000, 0x10000});
    CHECK_VEC(shaken.camera.GetTarget(), {-0x10000, -0x10000, 0x10000});
}

void TestTriggerStackAndFreeze()
{
    ControllerFixture fixture;
    soft3d::Creature player;
    player.SetCollisionBounds({{-0x10000, -0x10000, -0x10000},
                               {0x10000, 0x10000, 0x10000}});
    game::CameraTrigger first(&fixture.controller, &player);
    first.SetCollisionBounds({{-0x20000, -0x20000, -0x20000},
                              {0x20000, 0x20000, 0x20000}});
    first.SetMode(game::CameraController::FixedMode, {0x10000, 0, 0},
                  {0, 0, soft3d::fixedOne}, 0, nullptr, 0, false, 0);
    game::CameraTrigger second(&fixture.controller, &player);
    second.SetCollisionBounds(first.GetCollisionBounds());
    second.SetMode(game::CameraController::FrontFollow, {}, {0, 0, soft3d::fixedOne},
                   0x40000, nullptr, 0, false, 0);

    fixture.controller.SetMode(game::CameraController::OrbitFollow, {}, {0, 0, soft3d::fixedOne},
                               0x1a8000, nullptr, 0, false, 0);
    first.Update();
    CHECK(fixture.controller.GetMode() == game::CameraController::FixedMode);
    CHECK(fixture.controller.GetTriggerCount() == 1);
    CHECK(!first.IsOutside());
    second.Update();
    CHECK(fixture.controller.GetMode() == game::CameraController::FrontFollow);
    CHECK(fixture.controller.GetTriggerCount() == 2);

    second.SetCollisionBounds({{0x30000, 0x30000, 0x30000},
                               {0x40000, 0x40000, 0x40000}});
    second.Update();
    CHECK(fixture.controller.GetMode() == game::CameraController::FixedMode);
    CHECK(fixture.controller.GetTriggerCount() == 1);
    CHECK(second.IsOutside());

    fixture.controller.SetFrozen(true);
    first.SetCollisionBounds(second.GetCollisionBounds());
    first.Update();
    CHECK(fixture.controller.GetTriggerCount() == 1);
    fixture.controller.SetFrozen(false);
    CHECK(fixture.controller.GetMode() == game::CameraController::FixedMode);

    first.Update();
    CHECK(fixture.controller.GetTriggerCount() == 0);
    CHECK(fixture.controller.GetMode() == game::CameraController::FixedMode);
    CHECK(first.IsOutside());
}

void TestPathTriggerRestoreUsesCurrentPaths()
{
    ControllerFixture fixture;
    soft3d::Creature player;
    player.SetCollisionBounds({{-0x10000, -0x10000, -0x10000},
                               {0x10000, 0x10000, 0x10000}});
    game::CameraTrigger outer(&fixture.controller, &player);
    game::CameraTrigger inner(&fixture.controller, &player);
    const soft3d::ObjectBounds overlap{{-0x20000, -0x20000, -0x20000},
                                       {0x20000, 0x20000, 0x20000}};
    const soft3d::ObjectBounds separate{{0x30000, 0x30000, 0x30000},
                                        {0x40000, 0x40000, 0x40000}};
    outer.SetCollisionBounds(overlap);
    inner.SetCollisionBounds(overlap);

    auto outerPaths = std::make_unique<soft3d::CameraPathCollection>();
    CHECK(outerPaths->Append(soft3d::BezierCurve3(
        std::vector<soft3d::Vec3>{{0, 0, 0}, {0x100000, 0, 0}})));
    auto innerPaths = std::make_unique<soft3d::CameraPathCollection>();
    CHECK(innerPaths->Append(soft3d::BezierCurve3(
        std::vector<soft3d::Vec3>{{0x100000, 0, 0}, {0x200000, 0, 0}})));
    outer.SetMode(game::CameraController::Path, {}, {0, 0, soft3d::fixedOne}, 0x40000,
                  std::move(outerPaths), 0x1e0000, false, 2);
    inner.SetMode(game::CameraController::Path, {}, {0, 0, soft3d::fixedOne}, 0,
                  std::move(innerPaths), 0x1e0000, false, 2);

    outer.Update();
    inner.Update();
    CHECK_VEC(fixture.controller.GetDesiredPosition(), {0x100000, 0, 0});
    outer.SetCollisionBounds(separate);
    outer.Update();
    CHECK(fixture.controller.GetTriggerCount() == 1);
    CHECK_VEC(fixture.controller.GetDesiredPosition(), {0x100000, 0, 0});
    inner.SetCollisionBounds(separate);
    inner.Update();
    CHECK(fixture.controller.GetTriggerCount() == 0);
    CHECK_VEC(fixture.controller.GetDesiredPosition(), {0x100000, 0, 0});
    CHECK(fixture.controller.GetFollowDistance() == 0);
    CHECK_VEC(fixture.controller.GetDesiredTarget(), {0x10000, 0x40000, 0x30000});
}

void TestRecoveredAccessorsAndOrbit()
{
    ControllerFixture fixture;
    auto& controller = fixture.controller;
    const soft3d::Vec3 fixedDirection{0, 0, soft3d::fixedOne};
    controller.SetMode(game::CameraController::FixedMode, {}, fixedDirection,
                       0, nullptr, 0, false, 0);
    CHECK(controller.GetPreviousMode() == 0);
    CHECK_VEC(controller.GetSavedDirection(), {});
    CHECK(controller.GetSavedFollowDistance() == 0);
    controller.SetMode(game::CameraController::FrontFollow, {}, fixedDirection,
                       0x40000, nullptr, 0, false, 0);
    CHECK(controller.GetPreviousMode() == game::CameraController::FixedMode);
    CheckVec(controller.GetSavedDirection(), fixedDirection, __LINE__);
    CHECK(controller.GetSavedFollowDistance() == 0xa0000);
    CHECK_VEC(controller.GetUp(), {0, soft3d::fixedOne, 0});
    CheckVec(controller.GetDirection(), fixedDirection, __LINE__);

    int manager = 0;
    controller.SetUnitManager(&manager);
    CHECK(controller.GetUnitManager() == &manager);
    controller.SetUnitManager(nullptr);
    CHECK(controller.GetUnitManager() == nullptr);
    controller.SetMode(game::CameraController::FixedMode, {}, fixedDirection,
                       0, nullptr, 0, false, 0);
    CHECK(controller.GetTargetDistance() == soft3d::fixedOne);
    const soft3d::Vec3 target{0x30000, 0x40000, 0};
    controller.SetOrbitTarget(&target);
    CheckVec(controller.GetTarget(), target, __LINE__);
    CHECK(controller.GetTargetDistance() == 0x50000);
    controller.SetOrbitTarget(nullptr);
    CHECK(controller.GetTriggerCount() == 0 && controller.GetTrigger(0) == nullptr);

    ControllerFixture triggers;
    soft3d::Creature player;
    player.SetCollisionBounds({{-0x10000, -0x10000, -0x10000},
                               {0x10000, 0x10000, 0x10000}});
    game::CameraTrigger first(&triggers.controller, &player);
    first.SetCollisionBounds({{-0x20000, -0x20000, -0x20000},
                              {0x20000, 0x20000, 0x20000}});
    first.SetMode(game::CameraController::FixedMode, {0x10000, 0, 0}, fixedDirection,
                  0, nullptr, 0, false, 0);
    game::CameraTrigger second(&triggers.controller, &player);
    second.SetCollisionBounds(first.GetCollisionBounds());
    second.SetMode(game::CameraController::FixedMode, {0x20000, 0, 0}, fixedDirection,
                   0, nullptr, 0, false, 0);
    CHECK(!triggers.controller.HasSavedState());
    first.Update();
    CHECK(triggers.controller.HasSavedState());
    second.Update();
    CHECK(triggers.controller.GetTriggerCount() == 2);
    CHECK(triggers.controller.GetTrigger(0) == &first);
    CHECK(triggers.controller.GetTrigger(1) == &second);
    triggers.controller.UpdateTriggers();
    CHECK(triggers.controller.GetTriggerCount() == 2);
    CHECK_VEC(triggers.controller.GetPosition(), {0x20000, 0, 0});
    triggers.controller.ClearSavedState();
    CHECK(!triggers.controller.HasSavedState());

    ControllerFixture rotating;
    ControllerFixture stopped;
    ControllerFixture repeated;
    const soft3d::Vec3 center{0x10000, 0, 0};
    const soft3d::Vec3 orbitTarget{};
    auto prepare = [&](ControllerFixture& value, bool vertical) {
        value.controller.SetMode(game::CameraController::FixedMode, {}, fixedDirection,
                                 0, nullptr, 0, false, 0);
        value.controller.ConfigureOrbit(16, &center, &orbitTarget, vertical, false);
        CheckVec(value.controller.GetTarget(), orbitTarget, __LINE__);
        CHECK_VEC(value.controller.GetPosition(), {-0x10000, 0, 0});
    };
    prepare(rotating, false);
    prepare(stopped, false);
    prepare(repeated, true);
    stopped.controller.SetOrbitRotationEnabled(false);
    bool rotationObserved = false;
    bool repetitionObserved = false;
    for (int frame = 0; frame < 48; ++frame) {
        rotating.controller.Update();
        stopped.controller.Update();
        repeated.controller.Update();
        if (frame < 8) {
            CheckVec(rotating.controller.GetPosition(), stopped.controller.GetPosition(), __LINE__);
            CHECK(rotating.controller.GetPosition().x >= -0x10000);
            CHECK(rotating.controller.GetUp().y > 0);
        } else if (rotating.controller.GetPosition().x != stopped.controller.GetPosition().x ||
                   rotating.controller.GetPosition().z != stopped.controller.GetPosition().z) {
            rotationObserved = true;
        }
        if (rotating.controller.GetPosition().x != repeated.controller.GetPosition().x ||
            rotating.controller.GetPosition().z != repeated.controller.GetPosition().z) {
            repetitionObserved = true;
        }
    }
    CHECK(rotationObserved);
    CHECK(repetitionObserved);
}

void TestNativeSmoothingAndDirectFollow()
{
    ControllerFixture smoothed;
    smoothed.spot.SetRight({0xcccc, 0x1111, -0x2222});
    smoothed.controller.Reset();
    smoothed.controller.SetCollisionEnabled(false);
    smoothed.controller.SetMode(game::CameraController::FixedMode,
                                {0x80000, 0x50000, -0x20000}, {0, 0, soft3d::fixedOne},
                                0, nullptr, 0, true, 0);
    smoothed.controller.Update();
    CHECK_VEC(smoothed.controller.GetPosition(), {-1049620, 731341, 357346});
    CHECK_VEC(smoothed.controller.GetTarget(), {-998489, 710965, 358653});
    CHECK_VEC(smoothed.controller.GetRight(), {1673, 0, -65530});
    smoothed.controller.Update();
    CHECK_VEC(smoothed.controller.GetTarget(), {-840505, 670358, 319659});

    ControllerFixture direct;
    direct.spot.SetRight({0xcccc, 0x1111, -0x2222});
    direct.controller.Reset();
    direct.controller.SetCollisionEnabled(false);
    direct.controller.SetMode(game::CameraController::OrbitFollow, {}, {0, 0, soft3d::fixedOne},
                              0x1a8000, nullptr, 0, true, 0);
    direct.controller.SetDirectFollow(true, 0x8000);
    for (int frame = 0; frame < 12; ++frame) {
        direct.spot.SetPosition({0x10000 + (frame / 3) * 0x18000,
                                 0x20000 + (frame / 4) * 0x08000,
                                 0x30000 - (frame / 2) * 0x10000});
        direct.controller.Update(nullptr, frame == 5 || frame == 11);
        soft3d::Vec3 expectedTarget;
        bool hasExpectation = true;
        switch (frame) {
        case 0: expectedTarget = {65536, 260375, 196608}; break;
        case 1: expectedTarget = {65536, 258606, 196608}; break;
        case 3: expectedTarget = {66919, 255067, 194789}; break;
        case 5: expectedTarget = {69683, 252463, 191100}; break;
        case 11: expectedTarget = {91172, 246635, 168245}; break;
        default: hasExpectation = false; break;
        }
        if (hasExpectation) {
            CheckVec(direct.controller.GetTarget(), expectedTarget, __LINE__);
        }
        if (frame == 3) {
            CHECK_VEC(direct.controller.GetPosition(), {-1154876, 741379, 306300});
            CHECK_VEC(direct.controller.GetRight(), {-5958, 1, -65270});
        }
    }
}

} // namespace

int main()
{
    try {
        TestFixedAndFollowModes();
        TestFirstPersonAndFreeLook();
        TestPathsAndShake();
        TestTriggerStackAndFreeze();
        TestPathTriggerRestoreUsesCurrentPaths();
        TestRecoveredAccessorsAndOrbit();
        TestNativeSmoothingAndDirectFollow();
        std::cout << "game camera tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
