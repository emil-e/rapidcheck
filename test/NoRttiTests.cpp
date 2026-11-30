#include <rapidcheck.h>
#include <rapidcheck/state.h>

#include <sstream>
#include <vector>

#if RC_DETAIL_HAS_RTTI
#error "Expected RC_DETAIL_HAS_RTTI to be 0 when compiled without RTTI"
#endif

namespace {

struct CounterModel {
  int value = 0;
};

struct CounterSut {
  int value = 0;
};

struct AddCommand : public rc::state::Command<CounterModel, CounterSut> {
  int delta = *rc::gen::inRange(1, 10);

  void checkPreconditions(const CounterModel &s0) const override {
    RC_PRE(s0.value + delta <= 100);
  }

  void apply(CounterModel &s0) const override { s0.value += delta; }

  void run(const CounterModel &s0, CounterSut &sut) const override {
    sut.value += delta;
    RC_ASSERT(sut.value == s0.value + delta);
  }
};

struct ResetCommand : public rc::state::Command<CounterModel, CounterSut> {
  void apply(CounterModel &s0) const override { s0.value = 0; }

  void run(const CounterModel & /*s0*/, CounterSut &sut) const override {
    sut.value = 0;
    RC_ASSERT(sut.value == 0);
  }
};

struct CustomTag {};

} // namespace

int main() {
  // 1. Verify ShowType and Any work cleanly without RTTI and preserve ABI
  // compatibility with the linked rapidcheck library.
  auto anyVal = rc::detail::Any::of(std::string("nortti"));
  if (anyVal.get<std::string>() != "nortti") {
    return 1;
  }
  std::ostringstream typeOut;
  anyVal.showType(typeOut);
  if (typeOut.str() != "std::string") {
    return 2;
  }
  if (rc::detail::typeToString<CustomTag>() != "[unknown type]") {
    return 3;
  }

  // 2. Verify value properties and shrinking work when consumer disables RTTI.
  const bool valueOk =
      rc::check("vector size preserved", [](const std::vector<int> &xs) {
        RC_ASSERT(xs.size() == xs.size());
      });
  if (!valueOk) {
    return 4;
  }

  // 3. Verify stateful command sequences (<rapidcheck/state.h>) compile, run,
  // and format fallback command names without RTTI.
  const bool stateOk = rc::check("stateful counter without RTTI", []() {
    CounterModel s0;
    CounterSut sut;
    rc::state::check(
        s0, sut, rc::state::gen::execOneOfWithArgs<AddCommand, ResetCommand>());
  });
  if (!stateOk) {
    return 5;
  }

  return 0;
}
