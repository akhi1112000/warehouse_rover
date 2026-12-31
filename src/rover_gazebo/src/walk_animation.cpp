// Swings the legs and arms of a person model while it moves.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>

#include <gz/plugin/Register.hh>
#include <gz/sim/Joint.hh>
#include <gz/sim/Model.hh>
#include <gz/sim/System.hh>
#include <gz/sim/Util.hh>

namespace rover_gazebo
{
class WalkAnimation : public gz::sim::System,
                      public gz::sim::ISystemConfigure,
                      public gz::sim::ISystemPreUpdate
{
public:
  void Configure(const gz::sim::Entity & entity, const std::shared_ptr<const sdf::Element> &,
    gz::sim::EntityComponentManager &, gz::sim::EventManager &) override
  {
    model_ = gz::sim::Model(entity);
  }

  void PreUpdate(const gz::sim::UpdateInfo & info, gz::sim::EntityComponentManager & ecm) override
  {
    const double dt = std::chrono::duration<double>(info.dt).count();
    if (info.paused || dt <= 0.0) {
      return;
    }

    // speed = how far the person moved since the last step
    const auto position = gz::sim::worldPose(model_.Entity(), ecm).Pos();
    const double distance = started_ ? (position - last_position_).Length() : 0.0;
    last_position_ = position;
    started_ = true;
    if (distance > kMaxStep) {
      return;  // teleported with set_pose, not walking
    }
    const double speed = distance / dt;

    // 0 = standing, 1 = walking. Changes slowly so the legs do not jump
    const double target = std::min(speed / kFullSwingSpeed, 1.0);
    swing_ += (target - swing_) * std::min(dt / kBlendTime, 1.0);
    phase_ = std::fmod(phase_ + 2.0 * M_PI * distance / kStrideLength, 2.0 * M_PI);

    const double left_hip = MoveSide("left", phase_, ecm);
    const double right_hip = MoveSide("right", phase_ + M_PI, ecm);

    // the body drops a little when the legs are apart, so the feet stay on the floor
    const double lean = std::max(std::abs(left_hip), std::abs(right_hip));
    SetJoint("bob", -kLegLength * (1.0 - std::cos(lean)), ecm);
  }

private:
  double MoveSide(const std::string & side, double phase, gz::sim::EntityComponentManager & ecm)
  {
    const double hip = swing_ * kHipAngle * std::sin(phase);
    const double knee = -swing_ * kKneeAngle * std::max(0.0, std::cos(phase));  // bends going forward
    SetJoint(side + "_hip", hip, ecm);
    SetJoint(side + "_knee", knee, ecm);
    SetJoint(side + "_ankle", -0.8 * (hip + knee), ecm);
    SetJoint(side + "_shoulder", -swing_ * kArmAngle * std::sin(phase), ecm);  // opposite to the leg
    SetJoint(side + "_elbow", 0.12 + 0.35 * swing_, ecm);
    return hip;
  }

  void SetJoint(const std::string & name, double position, gz::sim::EntityComponentManager & ecm)
  {
    gz::sim::Joint joint(model_.JointByName(ecm, name));
    if (joint.Valid(ecm)) {
      joint.ResetPosition(ecm, {position});
      joint.ResetVelocity(ecm, {0.0});
    }
  }

  static constexpr double kHipAngle = 0.42;        // rad
  static constexpr double kKneeAngle = 0.85;       // rad
  static constexpr double kArmAngle = 0.38;        // rad
  static constexpr double kLegLength = 0.90;       // m
  static constexpr double kStrideLength = 1.40;    // m, two steps
  static constexpr double kFullSwingSpeed = 0.6;   // m/s
  static constexpr double kBlendTime = 0.25;       // s
  static constexpr double kMaxStep = 0.05;         // m

  gz::sim::Model model_{gz::sim::kNullEntity};
  gz::math::Vector3d last_position_;
  double phase_{0.0};
  double swing_{0.0};
  bool started_{false};
};
}  // namespace rover_gazebo

GZ_ADD_PLUGIN(rover_gazebo::WalkAnimation, gz::sim::System,
  rover_gazebo::WalkAnimation::ISystemConfigure, rover_gazebo::WalkAnimation::ISystemPreUpdate)
