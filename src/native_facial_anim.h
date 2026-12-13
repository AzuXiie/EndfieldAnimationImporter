#pragma once
#include "ahegao_expression.h"
#include "character_names.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace NativeFacialAnim {

enum class ClipKind : int {
 Animation = 0,
 Emotion = 1,
 Pose = 2
};

struct CurveTrack {
 std::string ctrlName;
 std::vector<float> samples; // Uniformly sampled over [0, duration], or 1 value for static Pose/Emotion.

 float Sample(float time, float duration) const {
  if (samples.empty()) return 0.f;
  if (samples.size() == 1 || duration <= 1e-4f) return std::isfinite(samples[0]) ? samples[0] : 0.f;
  const float u = std::clamp(time / duration, 0.f, 1.f) * static_cast<float>(samples.size() - 1);
  const size_t i0 = std::min(static_cast<size_t>(std::floor(u)), samples.size() - 1);
  const size_t i1 = std::min(i0 + 1, samples.size() - 1);
  const float frac = std::clamp(u - static_cast<float>(i0), 0.f, 1.f);
  const float a = std::isfinite(samples[i0]) ? samples[i0] : 0.f;
  const float b = std::isfinite(samples[i1]) ? samples[i1] : 0.f;
  return a + (b - a) * frac;
 }
};

struct ClipEntry {
 std::string id;
 std::string characterId; // e.g. "chr_0004_pelica" or "__shared__"
 std::string name;
 std::string displayName;
 std::string assetPath;
 std::string jsonPath;
 int64_t pathHash = 0;
 ClipKind kind = ClipKind::Animation;
 float duration = 0.f;
 bool loaded = false;
 bool loadFailed = false;
 std::vector<CurveTrack> curves;
};

struct BoneDeltaHint {
 float lowerCenterUpMm = 0.f;
 float upperCenterUpMm = 0.f;
 float cornerUpMm = 0.f;
 float cornerWideMm = 0.f;
 float lipsFwdMm = 0.f;
 float teethUpMm = 0.f;
 float jawDeg = 0.f;
 float upperLidDropMm = 0.f;
 float browRaiseMm = 0.f;
 bool hasMouth = false;
 bool hasEyes = false;
 bool hasBrows = false;
};

struct EvalResult {
 AhegaoExpression::StudioSlot slot{};
 int activeCurves = 0;
 int mappedControls = 0;
};

inline std::string ToLowerAscii(std::string_view s) {
 std::string out;
 out.reserve(s.size());
 for (unsigned char c : s) out.push_back(static_cast<char>(std::tolower(c)));
 return out;
}

inline bool IsWordBoundary(char c) {
 return !(std::isalnum(static_cast<unsigned char>(c)));
}

inline bool ContainsTokenBounded(std::string_view haystackLower, std::string_view tokenLower) {
 if (tokenLower.empty() || haystackLower.size() < tokenLower.size()) return false;
 size_t pos = 0;
 while ((pos = haystackLower.find(tokenLower, pos)) != std::string_view::npos) {
  const bool leftOk = (pos == 0) || IsWordBoundary(haystackLower[pos - 1]);
  const size_t end = pos + tokenLower.size();
  const bool rightOk = (end >= haystackLower.size()) || IsWordBoundary(haystackLower[end]);
  if (leftOk && rightOk) return true;
  pos += 1;
 }
 return false;
}

// Extracts operator slug from canonical ID like "chr_0004_pelica" -> "pelica".
inline std::string CharacterSlug(std::string_view charId) {
 const auto lower = ToLowerAscii(charId);
 const size_t p1 = lower.find('_');
 if (p1 == std::string::npos) return lower;
 const size_t p2 = lower.find('_', p1 + 1);
 if (p2 == std::string::npos || p2 + 1 >= lower.size()) return lower;
 return lower.substr(p2 + 1);
}

// Resolves which operator owns a facial animation path/name, or "__shared__" if generic.
inline std::string IdentifyCharacterFromText(std::string_view text) {
 const std::string lower = ToLowerAscii(text);
 if (lower.empty()) return "__shared__";

 // 1. Direct canonical chr_XXXX_name substring match first.
 const auto& allChars = CharacterNames::All();
 for (const auto& [id, label] : allChars) {
  (void)label;
  if (lower.find(id) != std::string::npos) return id;
 }

 // 2. Bounded slug match (longest slug first to avoid partial collisions).
 std::string bestId;
 size_t bestLen = 0;
 for (const auto& [id, label] : allChars) {
  (void)label;
  const std::string slug = CharacterSlug(id);
  if (slug.size() < 4) continue;
  if (slug.size() > bestLen && ContainsTokenBounded(lower, slug)) {
   bestId = id;
   bestLen = slug.size();
  }
 }
 if (!bestId.empty()) return bestId;

 // 3. Fallback regex-like scan for any unknown chr_NNNN_xxxx token.
 size_t pos = lower.find("chr_");
 if (pos != std::string::npos && pos + 9 < lower.size()) {
  size_t end = pos + 4;
  int digits = 0;
  while (end < lower.size() && std::isdigit(static_cast<unsigned char>(lower[end]))) {
   ++end;
   ++digits;
  }
  if (digits == 4 && end < lower.size() && lower[end] == '_') {
   ++end;
   const size_t slugStart = end;
   while (end < lower.size() && std::isalnum(static_cast<unsigned char>(lower[end]))) ++end;
   if (end > slugStart) return lower.substr(pos, end - pos);
  }
 }
 return "__shared__";
}

inline std::string CharacterGroupLabel(std::string_view charId) {
 if (charId.empty() || charId == "__shared__") return "通用／共用表情";
 return CharacterNames::Name(std::string(charId));
}

inline std::string FormatClipDisplayName(std::string_view rawName, std::string_view characterId, ClipKind kind, float duration) {
 std::string s(rawName);
 // Extract basename if a path was passed.
 if (const size_t slash = s.find_last_of("/\\"); slash != std::string::npos) {
  s = s.substr(slash + 1);
 }
 // Strip extensions.
 for (const char* ext : {".json", ".asset", ".anim"}) {
  const std::string sl = ToLowerAscii(s);
  const std::string el(ext);
  if (sl.size() > el.size() && sl.ends_with(el)) {
   s.resize(s.size() - el.size());
  }
 }
 // Strip repetitive Hypergryph prefixes.
 const char* prefixes[]{
  "data_facialmorph_anim_",
  "data_facialmorph_emotion_",
  "data_facialmorph_pose_",
  "facialmorph_anim_",
  "facialmorph_emotion_",
  "facialmorph_pose_",
  "data_facial_",
  "facialmorph_",
  "anim_"
 };
 bool stripped = true;
 while (stripped) {
  stripped = false;
  const std::string sl = ToLowerAscii(s);
  for (const char* p : prefixes) {
   const size_t n = std::char_traits<char>::length(p);
   if (sl.size() > n && sl.starts_with(p)) {
    s = s.substr(n);
    stripped = true;
    break;
   }
  }
 }
 // Strip redundant leading character id or slug if followed by '_' or '-'.
 if (!characterId.empty() && characterId != "__shared__") {
  const std::string sl = ToLowerAscii(s);
  const std::string idLow = ToLowerAscii(characterId);
  const std::string slug = CharacterSlug(characterId);
  if (sl.size() > idLow.size() + 1 && sl.starts_with(idLow) && (sl[idLow.size()] == '_' || sl[idLow.size()] == '-')) {
   s = s.substr(idLow.size() + 1);
  } else if (slug.size() >= 4 && sl.size() > slug.size() + 1 && sl.starts_with(slug) && (sl[slug.size()] == '_' || sl[slug.size()] == '-')) {
   s = s.substr(slug.size() + 1);
  }
 }
 if (s.empty()) s = std::string(rawName);

 char suffix[48]{};
 if (kind == ClipKind::Animation && duration > 0.01f) {
  std::snprintf(suffix, sizeof(suffix), " (%.1fs)", duration);
  s += suffix;
 } else if (kind == ClipKind::Emotion) {
  s += " (Emotion)";
 } else if (kind == ClipKind::Pose) {
  s += " (Pose)";
 }
 return s;
}

// Evaluates a loaded native facial clip at `time` and maps all evaluated SMC control weights into an Expression Studio slot.
inline EvalResult EvaluateClipToStudioSlot(
 const ClipEntry& clip,
 float time,
 const AhegaoExpression::StudioSlot& baseSlot,
 const std::unordered_map<std::string, BoneDeltaHint>* boneHints = nullptr) {
 EvalResult out{};
 auto& slot = out.slot;
 slot = {};
 slot.modified = true;
 slot.blushChannel = AhegaoExpression::NormalizeBlushChannel(baseSlot.blushChannel);
 slot.blushCap = std::clamp(baseSlot.blushCap, 0.10f, 1.0f);
 slot.breathAmp = 0.f; // Hold exact frame expression without extra artificial breathing oscillation.

 struct SideAcc {
  float sumL = 0.f, sumR = 0.f, sumOther = 0.f;
  int cntL = 0, cntR = 0, cntOther = 0;
  void Add(std::string_view lowerName, float v) {
   const bool isL = lowerName.find("_l_") != std::string_view::npos || lowerName.ends_with("_l") || lowerName.find("lf") != std::string_view::npos;
   const bool isR = lowerName.find("_r_") != std::string_view::npos || lowerName.ends_with("_r") || lowerName.find("rt") != std::string_view::npos;
   if (isL && !isR) { sumL = std::max(sumL, v); ++cntL; }
   else if (isR && !isL) { sumR = std::max(sumR, v); ++cntR; }
   else { sumOther = std::max(sumOther, v); ++cntOther; }
  }
  float Value() const {
   float bilateral = 0.f;
   if (cntL > 0 && cntR > 0) bilateral = 0.5f * (sumL + sumR);
   else if (cntL > 0) bilateral = sumL;
   else if (cntR > 0) bilateral = sumR;
   return std::max(bilateral, sumOther);
  }
 };

 SideAcc eyeClose{}, eyeSmile{}, eyeAttack{};
 SideAcc browSad{}, browAngry{}, browUp{}, browDown{};
 bool anyMapped = false;

 for (const auto& track : clip.curves) {
  const float rawW = track.Sample(time, clip.duration);
  if (!std::isfinite(rawW) || std::abs(rawW) < 1e-4f) continue;
  ++out.activeCurves;
  const float w = std::clamp(rawW, -1.5f, 1.5f);
  const float posW = std::max(0.f, w);
  const std::string low = ToLowerAscii(track.ctrlName);
  bool mapped = false;

  // 1. Exact Vowels (A/I/U/E/O)
  if (low == "a" || low == "mouth_a" || low == "vowel_a" || low == "phoneme_a") {
   slot.mouthA = std::max(slot.mouthA, posW); mapped = true;
  } else if (low == "i" || low == "mouth_i" || low == "vowel_i" || low == "phoneme_i") {
   slot.mouthI = std::max(slot.mouthI, posW); mapped = true;
  } else if (low == "u" || low == "mouth_u" || low == "vowel_u" || low == "phoneme_u") {
   slot.mouthU = std::max(slot.mouthU, posW); mapped = true;
  } else if (low == "e" || low == "mouth_e" || low == "vowel_e" || low == "phoneme_e") {
   slot.mouthE = std::max(slot.mouthE, posW); mapped = true;
  } else if (low == "o" || low == "mouth_o" || low == "vowel_o" || low == "phoneme_o") {
   slot.mouthO = std::max(slot.mouthO, posW); mapped = true;
  }
  // 2. Native Eye Controls
  else if (low.find("eye") != std::string::npos || low.find("blink") != std::string::npos || low.find("wink") != std::string::npos || low.find("lid") != std::string::npos) {
   if (low.find("close") != std::string::npos || low.find("blink") != std::string::npos || low.find("wink") != std::string::npos) {
    eyeClose.Add(low, posW); mapped = true;
   } else if (low.find("relax") != std::string::npos || low.find("smile") != std::string::npos || low.find("happy") != std::string::npos || low.find("joy") != std::string::npos || low.find("gentle") != std::string::npos) {
    eyeSmile.Add(low, posW); mapped = true;
   } else if (low.find("attack") != std::string::npos || low.find("angry") != std::string::npos || low.find("sharp") != std::string::npos || low.find("squint") != std::string::npos || low.find("narrow") != std::string::npos || low.find("serious") != std::string::npos) {
    eyeAttack.Add(low, posW); mapped = true;
   } else if (low.find("sad") != std::string::npos || low.find("worry") != std::string::npos || low.find("half") != std::string::npos) {
    eyeClose.Add(low, posW * 0.45f);
    eyeSmile.Add(low, posW * 0.35f);
    mapped = true;
   } else if (low.find("pupil") != std::string::npos || low.find("shrink") != std::string::npos || low.find("shock") != std::string::npos || low.find("surprise") != std::string::npos || low.find("fear") != std::string::npos) {
    slot.shrink = std::max(slot.shrink, posW * 0.75f);
    mapped = true;
   } else if (low.find("lookup") != std::string::npos || low.find("look_u") != std::string::npos || low.find("_up") != std::string::npos) {
    slot.gazeUp = std::max(slot.gazeUp, posW); mapped = true;
   } else if (low.find("lookdown") != std::string::npos || low.find("look_d") != std::string::npos || low.find("_dn") != std::string::npos || low.find("_down") != std::string::npos) {
    slot.gazeDown = std::max(slot.gazeDown, posW); mapped = true;
   } else if (low.find("cross") != std::string::npos || low.find("lookin") != std::string::npos) {
    slot.gazeCross = std::max(slot.gazeCross, posW); mapped = true;
   }
  }
  // 3. Native Brow Controls
  else if (low.find("brow") != std::string::npos) {
   if (low.find("attack") != std::string::npos || low.find("angry") != std::string::npos || low.find("fury") != std::string::npos || low.find("furrow") != std::string::npos || low.find("serious") != std::string::npos || low.find("frown") != std::string::npos) {
    browAngry.Add(low, posW); mapped = true;
   } else if (low.find("relax") != std::string::npos || low.find("sad") != std::string::npos || low.find("worry") != std::string::npos || low.find("trouble") != std::string::npos || low.find("grief") != std::string::npos || low.find("shy") != std::string::npos) {
    browSad.Add(low, posW); mapped = true;
   } else if (low.find("offset_u") != std::string::npos || low.find("_up") != std::string::npos || low.find("raise") != std::string::npos || low.find("surprise") != std::string::npos) {
    browUp.Add(low, posW); mapped = true;
   } else if (low.find("offset_d") != std::string::npos || low.find("_dn") != std::string::npos || low.find("_down") != std::string::npos || low.find("lower") != std::string::npos) {
    browDown.Add(low, posW); mapped = true;
   }
  }
  // 4. Emotion Material / Blush / Tongue
  else if (low.find("emotion_material") != std::string::npos || low.find("blush") != std::string::npos || low.find("cheek_red") != std::string::npos) {
   slot.blush = std::max(slot.blush, posW);
   if (low.find("shy") != std::string::npos) slot.blushChannel = 3;
   else if (low.find("disgust") != std::string::npos) slot.blushChannel = 1;
   mapped = true;
  } else if (low.find("tongue") != std::string::npos) {
   slot.tongue = std::max(slot.tongue, posW); mapped = true;
  }

  // 5. Bone-delta projection (for any mouth/lip/jaw or unmapped artist-authored SMC control!)
  if (!mapped && boneHints) {
   auto it = boneHints->find(track.ctrlName);
   if (it == boneHints->end()) it = boneHints->find(low);
   if (it != boneHints->end()) {
    const auto& h = it->second;
    if (h.hasMouth) {
     slot.lowerCenterUpMm += h.lowerCenterUpMm * w;
     slot.upperCenterUpMm += h.upperCenterUpMm * w;
     slot.cornerUpMm += h.cornerUpMm * w;
     slot.cornerWideMm += h.cornerWideMm * w;
     slot.lipsFwdMm += h.lipsFwdMm * w;
     slot.teethUpMm += h.teethUpMm * w;
     slot.jawDeg += h.jawDeg * w;
     mapped = true;
    }
    if (h.hasEyes && std::abs(h.upperLidDropMm) > 0.2f) {
     // Typical full eyelid close drop is ~6-8mm.
     eyeClose.Add(low, std::clamp((h.upperLidDropMm * w) / 7.0f, 0.f, 1.f));
     mapped = true;
    }
    if (h.hasBrows && std::abs(h.browRaiseMm) > 0.2f) {
     const float norm = std::clamp((h.browRaiseMm * w) / 5.5f, -1.f, 1.f);
     if (norm > 0.f) browUp.Add(low, norm);
     else browDown.Add(low, -norm);
     mapped = true;
    }
   }
  }

  // 6. Keyword fallback for unmapped mouth/lip/jaw controls (when no SMC bone hint is loaded)
  if (!mapped && (low.find("mouth") != std::string::npos || low.find("lip") != std::string::npos || low.find("jaw") != std::string::npos || low.find("smile") != std::string::npos)) {
   if (low.find("smile") != std::string::npos || low.find("happy") != std::string::npos || low.find("joy") != std::string::npos || low.find("grin") != std::string::npos || low.find("corner_u") != std::string::npos) {
    slot.cornerUpMm += 3.2f * posW;
    slot.cornerWideMm += 2.2f * posW;
    mapped = true;
   } else if (low.find("sad") != std::string::npos || low.find("frown") != std::string::npos || low.find("angry") != std::string::npos || low.find("attack") != std::string::npos || low.find("corner_d") != std::string::npos) {
    slot.cornerUpMm -= 2.8f * posW;
    mapped = true;
   } else if (low.find("wide") != std::string::npos || low.find("stretch") != std::string::npos) {
    slot.cornerWideMm += 3.0f * posW;
    mapped = true;
   } else if (low.find("narrow") != std::string::npos || low.find("pucker") != std::string::npos || low.find("kiss") != std::string::npos || low.find("pout") != std::string::npos) {
    slot.cornerWideMm -= 2.5f * posW;
    slot.archNarrow += 0.45f * posW;
    slot.lipsFwdMm += 1.8f * posW;
    mapped = true;
   } else if (low.find("open") != std::string::npos || low.find("jaw") != std::string::npos || low.find("scream") != std::string::npos || low.find("shout") != std::string::npos) {
    slot.jawDeg += 5.5f * posW;
    slot.lowerCenterUpMm -= 5.0f * posW;
    slot.teethUpMm -= 3.5f * posW;
    mapped = true;
   } else if (low.find("close") != std::string::npos || low.find("press") != std::string::npos || low.find("tight") != std::string::npos) {
    slot.lowerCenterUpMm += 1.2f * posW;
    slot.upperCenterUpMm -= 0.8f * posW;
    mapped = true;
   } else if (low.find("relax") != std::string::npos) {
    slot.cornerUpMm += 1.2f * posW;
    slot.lowerCenterUpMm -= 0.8f * posW;
    mapped = true;
   }
  }

  if (mapped) {
   ++out.mappedControls;
   anyMapped = true;
  }
 }

 slot.eyeClose = std::max(slot.eyeClose, eyeClose.Value());
 slot.eyeSmile = std::max(slot.eyeSmile, eyeSmile.Value());
 slot.eyeAttack = std::max(slot.eyeAttack, eyeAttack.Value());
 slot.browSad = std::max(slot.browSad, browSad.Value());
 slot.browAngry = std::max(slot.browAngry, browAngry.Value());
 slot.browOffset = std::clamp(browUp.Value() - browDown.Value(), -1.0f, 1.0f);
 if (!anyMapped) {
  slot.modified = baseSlot.modified;
 }
 slot.Clamp();
 return out;
}

} // namespace NativeFacialAnim
