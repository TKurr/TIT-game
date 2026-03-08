#pragma once

#include <string>
#include "utils/Dialog.hpp"
class Unit;

class Effect
{
protected:
  std::string name;
  std::string description;
  int duration;
  int remainingDuration;
  bool isPermanent;      // permanent biasanya untuk item
  bool isMultiplicative; // damagenya multiplicative berarti pake persen
  float amount;          // klo multiplicative, pake persen (2x = 200) | klo additive (kebalikannya), pake angka biasa

public:
  Effect(std::string name, std::string description, int duration, bool isPermanent, bool isMultiplicative, float amount);
  Effect(const Effect &other);
  virtual ~Effect();

  // Getter
  std::string getName();
  std::string getDescription();
  int getDuration();
  int getRemainingDuration();
  bool getPermanent();
  bool getMultiplicative();
  float getAmount();

  // Setter
  void setRemainingDuration(int remainingDuration);
  void setDuration(int duration);
  void setName(std::string name);
  void setDescription(std::string description);
  void setPermanent(bool isPermanent);
  void setMultiplicative(bool isMultiplicative);
  void setAmount(float amount);
  bool isExpired();
  virtual std::string getTarget() = 0;
  void reduceRemainingDuration(Unit *, Dialog &);
  void addRemainingDuration(Dialog &);
  void resetRemainingDuration(Unit *other, Dialog &);
  virtual std::string getType() = 0;

  bool isSame(Effect *);

  // Apply & remove
  virtual void apply(Unit *, Dialog &);
  virtual void remove(Unit *, Dialog &);
  virtual Effect *clone() const = 0;
};
