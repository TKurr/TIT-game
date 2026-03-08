#include "CoreClasses/Effects/Effect.hpp"
#include <iostream>
#include "Units/Unit.hpp"

Effect::Effect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount)
{

  this->name = name;
  this->description = description;
  this->duration = duration;
  this->remainingDuration = duration;
  this->isPermanent = isPermanent;
  this->isMultiplicative = isMultiplicative;
  this->amount = amount;
}

Effect::Effect(const Effect &other)
    : name(other.name),
      description(other.description),
      duration(other.duration),
      remainingDuration(other.remainingDuration),
      isPermanent(other.isPermanent),
      isMultiplicative(other.isMultiplicative),
      amount(other.amount)
{
}

Effect::~Effect() {}

// Getter
std::string Effect::getName() { return name; }
std::string Effect::getDescription() { return description; }
int Effect::getDuration() { return duration; }
int Effect::getRemainingDuration() { return remainingDuration; }

bool Effect::getPermanent() { return isPermanent; }

bool Effect::getMultiplicative() { return isMultiplicative; }
float Effect::getAmount() { return amount; }

// Setter
void Effect::setRemainingDuration(int remainingDuration) { this->remainingDuration = remainingDuration; }
void Effect::setDuration(int duration) { this->duration = duration; }
void Effect::setName(std::string name) { this->name = name; }
void Effect::setDescription(std::string description) { this->description = description; }
void Effect::setPermanent(bool isPermanent) { this->isPermanent = isPermanent; }
void Effect::setMultiplicative(bool isMultiplicative) { this->isMultiplicative = isMultiplicative; }
void Effect::setAmount(float amount) { this->amount = amount; }
bool Effect::isExpired() { return this->remainingDuration == 0 && this->isPermanent == false; }
void Effect::reduceRemainingDuration(Unit *other, Dialog &dialog)
{
  remainingDuration--;
  dialog.push(other->getName() + ": " + name + "'s duration was reduced to " + std::to_string(remainingDuration) + " turn(s).");
}

void Effect::addRemainingDuration(Dialog &dialog)
{
  remainingDuration++;
  dialog.push(name + "'s duration was extended to " + std::to_string(remainingDuration) + " turn(s).");
}

void Effect::resetRemainingDuration(Unit *other, Dialog &dialog)
{
  remainingDuration = duration;
  dialog.push(other->getName() + ": " + name + "'s duration was reset to full (" + std::to_string(duration) + " turn(s)).");
}
// Operator
bool Effect::isSame(Effect *other)
{
  return name == other->name &&
         description == other->description &&
         //  duration == other->duration &&
         isPermanent == other->isPermanent &&
         isMultiplicative == other->isMultiplicative &&
         amount == other->amount;
}

void Effect::apply(Unit *other, Dialog &dialog)
{
  dialog.push(other->getName() + " is now affected by " + this->name + ".");
}

void Effect::remove(Unit *other, Dialog &dialog)
{
  dialog.push(this->name + " on " + other->getName() + " has expired.");
}