
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <utility>

using ull = unsigned long long;
using ul = unsigned long;
using ui = unsigned;
using ill = long long;

using ii = std::pair<int, int>;
using vii = std::vector<ii>;
using ff = std::pair<float, float>;
using vff = std::vector<ff>;

namespace utils {


using namespace std;

template<class T_Seed = std::random_device,
  class T_Engine = std::default_random_engine,
  class T_intType = short int,
  class T_Distribution = std::uniform_int_distribution<T_intType>>
struct RNG_Config
{
  using Seed = T_Seed;
  using Engine = T_Engine;
  // supported int Types // check https://en.cppreference.com/w/cpp/header/random
  // short, int, long, long long,
  // ui short, ui int, ui long, or ull
  using intType = T_intType;
  using Distribution = T_Distribution;
};

template<class Config = RNG_Config<>> class RNG
{
private:
  using Seed = typename Config::Seed;
  using Engine = typename Config::Engine;
  using intType = typename Config::intType;
  using Distribution = typename Config::Distribution;

  Seed seed;
  Engine engine{ seed() };
  const intType m_min{ std::numeric_limits<intType>::min() };
  const intType m_max{ std::numeric_limits<intType>::max() };
  Distribution distribution = Distribution(m_min, m_max);

public:
  intType max() const { return m_max; }
  intType min() const { return m_min; }

  RNG(intType t_min, intType t_max) : m_min{ t_min }, m_max{ t_max }, distribution{ Distribution(m_min, m_max) } {}
  RNG() {}

  intType operator()()
  {
    // auto m_rng = [&]() { return distribution(engine); };
    // intType rpta = m_rng();

    // return rpta;

    // return [&]() { return distribution(engine); }();
    return distribution(engine);
  }
};


using li_config =
  utils::RNG_Config<std::random_device, std::default_random_engine, long int, std::uniform_int_distribution<long int>>;
using i_config =
  utils::RNG_Config<std::random_device, std::default_random_engine, int, std::uniform_int_distribution<int>>;
using si_config = utils::
  RNG_Config<std::random_device, std::default_random_engine, short int, std::uniform_int_distribution<short int>>;

}// namespace utils
