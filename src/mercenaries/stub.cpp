// stand-ins for Black's game patches (src/game), which replace Black functions by address and so cannot be linked
// against Mercenaries' image. the host keeps calling these; they do nothing game-specific
#include <string>

#include "common/options.h"
#include "game/weapons.h"

namespace weapons {
View Current() { return {}; }
void Give(int) {}
void FillAmmo() {}
void FillMedkits() {}
void AddSuppressor() {}
void SuppressorButton(bool) {}
}  // namespace weapons

namespace game {
// no game language switching: the game runs in its own default language
bool LanguageAvailable(const std::string& code) { return code == "int"; }
// no HUD hook: the touch controls stay up
bool HudShown() { return true; }
}  // namespace game
