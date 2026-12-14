// Runtime scanner, loader, timeline player, and Expression Studio reflector
// for Arknights: Endfield's native per-character SkeletalMorph facial animations.
// Included inside diagnostic.cpp's anonymous namespace right after ahegao_expression_runtime.inc.

struct NativeFacialIl2CppExtra {
 void* (__fastcall* class_get_method_from_name)(void*, const char*, int) = nullptr;
 void (__fastcall* field_static_get_value)(void*, void*) = nullptr;
 void* (__fastcall* class_get_type)(void*) = nullptr;
 void* (__fastcall* type_get_object)(void*) = nullptr;
 bool (__fastcall* class_is_valuetype)(void*) = nullptr;
 void* (__fastcall* class_get_element_class)(void*) = nullptr;
 int32_t (__fastcall* array_element_size)(void*) = nullptr;
 void* (__fastcall* method_get_return_type)(void*) = nullptr;
 bool (__fastcall* type_is_byref)(void*) = nullptr;
 int (__fastcall* type_get_type)(void*) = nullptr;
 void* (__fastcall* class_get_nested_types)(void*, void**) = nullptr;
 bool loaded = false;
 bool attempted = false;

 bool EnsureLoaded() {
  if (attempted) return loaded;
  attempted = true;
  if (!smcIl2Cpp.EnsureLoaded()) return false;
  const HMODULE mod = GetModuleHandleW(L"GameAssembly.dll");
  if (!mod) return false;
  auto sym = [&](auto& fn, const char* name) {
   fn = reinterpret_cast<std::decay_t<decltype(fn)>>(GetProcAddress(mod, name));
   return fn != nullptr;
  };
  loaded =
   sym(class_get_method_from_name, "il2cpp_class_get_method_from_name") &&
   sym(field_static_get_value, "il2cpp_field_static_get_value") &&
   sym(class_get_type, "il2cpp_class_get_type") &&
   sym(type_get_object, "il2cpp_type_get_object") &&
   sym(class_is_valuetype, "il2cpp_class_is_valuetype") &&
   sym(class_get_element_class, "il2cpp_class_get_element_class");
  sym(array_element_size, "il2cpp_array_element_size");
  sym(method_get_return_type, "il2cpp_method_get_return_type");
  sym(type_is_byref, "il2cpp_type_is_byref");
  sym(type_get_type, "il2cpp_type_get_type");
  sym(class_get_nested_types, "il2cpp_class_get_nested_types");
  return loaded;
 }
} nativeFacialIl2Cpp;

struct NativeFacialManifestScan {
 bool active = false;
 uint32_t pinRm = 0;
 uint32_t pinManifest = 0;
 uint32_t pinManData = 0;
 uint32_t pinEnum = 0;
 void* enumSelf = nullptr;
 void* mtdMoveNext = nullptr;
 void* mtdGetCurrent = nullptr;
 void* mtdPathToStr = nullptr;
 const char* mmapAddr = nullptr;
 const char* mmapEnd = nullptr;
 const char* dataAddr = nullptr;
 const char* strBaseAddr = nullptr;
 bool baseResolved = false;
 bool pathIsRefValue = false;
 int refValueOffsetShift = 0;
 int offPath = -1;
 int curFieldShift = 0;
 bool curIsBoxedVal = false;
 bool pathIsVal = false;
 int capacity = 0;
 int visited = 0;
 int hits = 0;
 int failStreak = 0;
 bool loggedFirstPath = false;
};

struct NativeFacialRuntime {
 bool scanPending = false;
 bool autoScanned = false;
 bool cacheTried = false;
 bool loadPending = false;
 bool playing = false;
 bool dirty = false;
 bool autoReflect = true;
 float time = 0.f;
 std::string selectedCharacter;
 std::string selectedClipId;
 std::string status = "請按「重新掃描角色表情動畫」";
 NativeFacialManifestScan manifestScan;

 std::vector<NativeFacialAnim::ClipEntry> clips;
 std::vector<std::string> characterOrder; // Sorted character IDs that have >= 1 clip.
 std::set<std::string> validatedCharacters;
 std::unordered_map<std::string, size_t> clipIndexById;
 std::unique_ptr<Pins> clipPins;
 std::unordered_map<std::string, void*> clipObjById;
 std::unordered_map<std::string, NativeFacialAnim::BoneDeltaHint> cachedBoneHints;
 void* cachedHintSmcCore = nullptr;
 std::string cachedHintIdentity;

 // Cached IL2CPP classes / methods
 bool contractsChecked = false;
 void* clsResourceManager = nullptr;
 void* clsJsonAssetLoader = nullptr;
 void* clsMorphDefine = nullptr;
 void* clsAnimSO = nullptr;
 void* clsEmotionSO = nullptr;
 void* clsPoseSO = nullptr;
 void* clsAnimJson = nullptr;
 void* clsEmotionJson = nullptr;
 void* clsPoseJson = nullptr;
 void* clsAnimConfig = nullptr;
 void* clsGameInstance = nullptr;
 void* clsAnimCurve = nullptr;
 void* clsCharEmotionBeh = nullptr;
 void* clsTagConfigSet = nullptr;
 void* clsGameplayTag = nullptr;
 void* clsAnimator = nullptr;
 void* clsRuntimeAnimCtrl = nullptr;
 void* clsAnimClip = nullptr;

 void* mtdRmGetInstance = nullptr;
 void* mtdRmCheckExistsJson = nullptr;
 void* mtdLoaderLoadAnim = nullptr;
 void* mtdLoaderLoadEmotion = nullptr;
 void* mtdLoaderLoadPose = nullptr;
 void* mtdLoaderTryLoadManaged = nullptr;
 void* mtdLoaderTryLoadManagedAnim = nullptr;
 void* mtdLoaderGetJsonPath = nullptr;
 void* mtdDefineGetAnimPathByName = nullptr;
 void* mtdDefineGetEmoPathByName = nullptr;
 void* mtdDefineGetAnimPathByTag = nullptr;
 void* mtdDefineGetEmoPathByTag = nullptr;
 void* mtdDefineGetPosePathByTag = nullptr;
 void* mtdDefineGetAnimHashByTag = nullptr;
 void* mtdDefineGetEmoHashByTag = nullptr;
 void* mtdDefineGetPoseHashByTag = nullptr;
 void* mtdTagRequest = nullptr;
 void* mtdTagGetName = nullptr;
 void* mtdTagGetTagNode = nullptr;
 void* mtdTagGetSubTags = nullptr;
 void* mtdCurveEvaluate = nullptr;
 void* mtdCurveGetLength = nullptr;
 void* mtdAnimatorGetCtrl = nullptr;
 void* mtdCtrlGetClips = nullptr;
 void* mtdAnimClipGetLen = nullptr;
 void* mtdAnimClipSample = nullptr;
 void* mtdAnimClipGetEvents = nullptr;

 NativeFacialAnim::ClipEntry* SelectedClip() {
  auto it = clipIndexById.find(selectedClipId);
  if (it == clipIndexById.end() || it->second >= clips.size()) return nullptr;
  return &clips[it->second];
 }
 const NativeFacialAnim::ClipEntry* SelectedClip() const {
  auto it = clipIndexById.find(selectedClipId);
  if (it == clipIndexById.end() || it->second >= clips.size()) return nullptr;
  return &clips[it->second];
 }
} nativeFacial;

// ---- Safe IL2CPP metadata & memory helpers ----

bool NfLooksLikePtr(const void* p) {
 const uintptr_t v = reinterpret_cast<uintptr_t>(p);
 return v >= 0x10000ULL && v < 0x00007FFFFFFFFFFFULL;
}

void* NfSafeObjectGetClass(void* obj) {
 if (!NfLooksLikePtr(obj) || !smcIl2Cpp.EnsureLoaded()) return nullptr;
 __try {
  void* cls = smcIl2Cpp.object_get_class(obj);
  if (!NfLooksLikePtr(cls)) return nullptr;
  const char* cn = smcIl2Cpp.class_get_name(cls);
  if (!NfLooksLikePtr(cn) || !cn[0]) return nullptr;
  return cls;
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return nullptr;
 }
}

const char* NfSafeClassGetName(void* cls) {
 if (!NfLooksLikePtr(cls) || !smcIl2Cpp.EnsureLoaded()) return nullptr;
 __try {
  const char* cn = smcIl2Cpp.class_get_name(cls);
  return (NfLooksLikePtr(cn) && cn[0]) ? cn : nullptr;
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return nullptr;
 }
}

bool NfSafeClassIsValueType(void* cls) {
 if (!NfLooksLikePtr(cls) || !nativeFacialIl2Cpp.EnsureLoaded()) return false;
 __try {
  return nativeFacialIl2Cpp.class_is_valuetype(cls);
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return false;
 }
}

void* NfSafeClassGetMethod(void* cls, const char* name, int argc) {
 if (!NfLooksLikePtr(cls) || !name || !nativeFacialIl2Cpp.EnsureLoaded()) return nullptr;
 __try {
  return nativeFacialIl2Cpp.class_get_method_from_name(cls, name, argc);
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return nullptr;
 }
}

void* NfFindNestedClass(void* parentCls, const char* nestedName) {
 if (!NfLooksLikePtr(parentCls) || !nestedName || !nativeFacialIl2Cpp.EnsureLoaded() || !nativeFacialIl2Cpp.class_get_nested_types) return nullptr;
 __try {
  void* it = nullptr;
  while (void* nested = nativeFacialIl2Cpp.class_get_nested_types(parentCls, &it)) {
   const char* cn = smcIl2Cpp.class_get_name(nested);
   if (cn && std::strcmp(cn, nestedName) == 0) return nested;
  }
 } __except (EXCEPTION_EXECUTE_HANDLER) {
 }
 return nullptr;
}

void* NfFindClass(const char* nsWant, const char* nameWant) {
 if (!smcIl2Cpp.EnsureLoaded()) return nullptr;
 void* dom = smcIl2Cpp.domain_get();
 if (!dom) return nullptr;
 size_t asmCount = 0;
 void** asms = smcIl2Cpp.domain_get_assemblies(dom, &asmCount);
 if (!asms) return nullptr;
 for (size_t i = 0; i < asmCount; ++i) {
  void* img = smcIl2Cpp.assembly_get_image(asms[i]);
  if (!img) continue;
  const size_t clsCount = smcIl2Cpp.image_get_class_count(img);
  for (size_t c = 0; c < clsCount; ++c) {
   void* cls = smcIl2Cpp.image_get_class(img, c);
   if (!cls) continue;
   const char* cn = smcIl2Cpp.class_get_name(cls);
   if (!cn || std::strcmp(cn, nameWant) != 0) continue;
   const char* cns = smcIl2Cpp.class_get_namespace(cls);
   if (!nsWant || !nsWant[0] || (cns && std::strcmp(cns, nsWant) == 0)) return cls;
  }
 }
 return nullptr;
}

void* NfFindField(void* cls, const char* name, bool allowStatic = false) {
 if (!NfLooksLikePtr(cls) || !name || !smcIl2Cpp.EnsureLoaded()) return nullptr;
 __try {
  void* cur = cls;
  for (int depth = 0; NfLooksLikePtr(cur) && depth < 12; ++depth, cur = smcIl2Cpp.class_get_parent(cur)) {
   void* it = nullptr;
   while (void* f = smcIl2Cpp.class_get_fields(cur, &it)) {
    const char* fn = smcIl2Cpp.field_get_name(f);
    if (!fn || std::strcmp(fn, name) != 0) continue;
    const bool isStatic = (smcIl2Cpp.field_get_flags(f) & 0x10) != 0;
    if (isStatic != allowStatic) continue;
    return f;
   }
  }
 } __except (EXCEPTION_EXECUTE_HANDLER) {
 }
 return nullptr;
}

int NfFieldOffset(void* cls, const char* name) {
 void* f = NfFindField(cls, name, false);
 if (!f) return -1;
 __try {
  const size_t off = smcIl2Cpp.field_get_offset(f);
  return (off < 8192) ? static_cast<int>(off) : -1;
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return -1;
 }
}

bool NfReadStaticPtr(void* cls, const char* name, void** outPtr) {
 *outPtr = nullptr;
 if (!cls || !nativeFacialIl2Cpp.EnsureLoaded()) return false;
 void* f = NfFindField(cls, name, true);
 if (!f) return false;
 __try {
  nativeFacialIl2Cpp.field_static_get_value(f, outPtr);
  return *outPtr != nullptr;
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  *outPtr = nullptr;
  return false;
 }
}

bool NfReadFloatRaw(const void* base, int offset, float* outVal) {
 *outVal = 0.f;
 if (!base || offset < 0) return false;
 __try {
  const float v = *reinterpret_cast<const float*>(static_cast<const char*>(base) + offset);
  if (!std::isfinite(v)) return false;
  *outVal = v;
  return true;
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return false;
 }
}

bool NfReadInt32Raw(const void* base, int offset, int32_t* outVal) {
 *outVal = 0;
 if (!base || offset < 0) return false;
 __try {
  *outVal = *reinterpret_cast<const int32_t*>(static_cast<const char*>(base) + offset);
  return true;
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return false;
 }
}

bool NfReadInt64Raw(const void* base, int offset, int64_t* outVal) {
 *outVal = 0;
 if (!base || offset < 0) return false;
 __try {
  *outVal = *reinterpret_cast<const int64_t*>(static_cast<const char*>(base) + offset);
  return true;
 } __except (EXCEPTION_EXECUTE_HANDLER) {
  return false;
 }
}

bool NfReadUtf8StringRaw(const void* strObj, std::string& out) {
 out.clear();
 if (!strObj) return false;
 if (runtime && runtime->copy_managed_string) {
  char buf[1024]{};
  if (runtime->copy_managed_string(runtime->context, strObj, buf, sizeof(buf)) == BE_Result_Ok && buf[0]) {
   out = buf;
   return true;
  }
 }
 char ascii[512]{};
 if (SmcReadAsciiStringRaw(strObj, ascii, sizeof(ascii))) {
  out = ascii;
  return true;
 }
 return false;
}

void* NfInvoke(void* method, void* self = nullptr, void** args = nullptr, bool* ok = nullptr) {
 if (ok) *ok = false;
 if (!method || !runtime) return nullptr;
 void* exc = nullptr;
 void* res = InvokeGuarded(method, self, args, &exc);
 if (exc) return nullptr;
 if (ok) *ok = true;
 return res;
}

bool NfResolveContracts() {
 if (nativeFacial.contractsChecked) return nativeFacial.mtdCurveEvaluate != nullptr;
 nativeFacial.contractsChecked = true;
 if (!nativeFacialIl2Cpp.EnsureLoaded() || !runtime) return false;

 nativeFacial.clsResourceManager = NfFindClass("Beyond.Resource", "ResourceManager");
 nativeFacial.clsJsonAssetLoader = NfFindClass("Beyond.Gameplay.View.SkeletalMorph", "SkeletalMorphJsonAssetLoader");
 nativeFacial.clsMorphDefine = NfFindClass("Beyond.Gameplay.Core", "SkeletalMorphDefine");
 nativeFacial.clsAnimSO = NfFindClass("Beyond.Gameplay.View.SkeletalMorph", "SkeletalMorphAnimSO");
 nativeFacial.clsEmotionSO = NfFindClass("Beyond.Gameplay.View.SkeletalMorph", "SkeletalMorphEmotionSO");
 nativeFacial.clsPoseSO = NfFindClass("Beyond.Gameplay.View.SkeletalMorph", "SkeletalMorphPoseSO");
 nativeFacial.clsAnimJson = NfFindClass("Beyond.Gameplay.View.SkeletalMorph", "SkeletalMorphAnimJsonData");
 nativeFacial.clsEmotionJson = NfFindClass("Beyond.Gameplay.View.SkeletalMorph", "SkeletalMorphEmotionJsonData");
 nativeFacial.clsPoseJson = NfFindClass("Beyond.Gameplay.View.SkeletalMorph", "SkeletalMorphPoseJsonData");
 nativeFacial.clsAnimConfig = NfFindClass("Beyond.Gameplay.View.Animation", "AnimationConfig");
 nativeFacial.clsGameInstance = NfFindClass("Beyond.Gameplay", "GameInstance");
 nativeFacial.clsAnimCurve = NfFindClass("UnityEngine", "AnimationCurve");
 nativeFacial.clsCharEmotionBeh = NfFindClass("Beyond.Gameplay.View.Animation", "CharacterEmotionBehaviour");
 nativeFacial.clsTagConfigSet = NfFindClass("Beyond.Gameplay", "GameplayTagConfigSet");
 nativeFacial.clsGameplayTag = NfFindClass("Beyond.Gameplay.Core", "GameplayTag");
 nativeFacial.clsAnimator = NfFindClass("UnityEngine", "Animator");
 nativeFacial.clsRuntimeAnimCtrl = NfFindClass("UnityEngine", "RuntimeAnimatorController");
 nativeFacial.clsAnimClip = NfFindClass("UnityEngine", "AnimationClip");

 auto gm = [&](void* cls, const char* name, int argc) -> void* {
  return cls ? NfSafeClassGetMethod(cls, name, argc) : nullptr;
 };
 nativeFacial.mtdRmGetInstance = gm(nativeFacial.clsResourceManager, "get_instance", 0);
 nativeFacial.mtdRmCheckExistsJson = gm(nativeFacial.clsResourceManager, "CheckExistsJson", 1);
 nativeFacial.mtdLoaderLoadAnim = gm(nativeFacial.clsJsonAssetLoader, "LoadAnimation", 1);
 nativeFacial.mtdLoaderLoadEmotion = gm(nativeFacial.clsJsonAssetLoader, "LoadEmotion", 1);
 nativeFacial.mtdLoaderLoadPose = gm(nativeFacial.clsJsonAssetLoader, "LoadPose", 1);
 nativeFacial.mtdLoaderTryLoadManaged = gm(nativeFacial.clsJsonAssetLoader, "TryLoadManaged", 3);
 nativeFacial.mtdLoaderTryLoadManagedAnim = gm(nativeFacial.clsJsonAssetLoader, "TryLoadManagedAnimation", 2);
 nativeFacial.mtdLoaderGetJsonPath = gm(nativeFacial.clsJsonAssetLoader, "GetJsonPathFromAssetPath", 1);
 nativeFacial.mtdDefineGetAnimPathByName = gm(nativeFacial.clsMorphDefine, "GetMorphAnimationPathByName", 1);
 nativeFacial.mtdDefineGetEmoPathByName = gm(nativeFacial.clsMorphDefine, "GetEmotionPathByName", 1);
 nativeFacial.mtdDefineGetAnimPathByTag = gm(nativeFacial.clsMorphDefine, "GetMorphAnimationPathByTag", 1);
 nativeFacial.mtdDefineGetEmoPathByTag = gm(nativeFacial.clsMorphDefine, "GetEmotionPathByTag", 1);
 nativeFacial.mtdDefineGetPosePathByTag = gm(nativeFacial.clsMorphDefine, "GetMorphPosePathByTag", 1);
 nativeFacial.mtdDefineGetAnimHashByTag = gm(nativeFacial.clsMorphDefine, "GetMorphAnimationPathHashByTag", 1);
 nativeFacial.mtdDefineGetEmoHashByTag = gm(nativeFacial.clsMorphDefine, "GetEmotionPathHashByTag", 1);
 nativeFacial.mtdDefineGetPoseHashByTag = gm(nativeFacial.clsMorphDefine, "GetMorphPosePathHashByTag", 1);
 nativeFacial.mtdTagRequest = gm(nativeFacial.clsGameplayTag, "RequestTag", 1);
 nativeFacial.mtdTagGetName = gm(nativeFacial.clsGameplayTag, "GetTagName", 0);
 nativeFacial.mtdTagGetTagNode = gm(nativeFacial.clsGameplayTag, "GetTagNode", 0);
 nativeFacial.mtdTagGetSubTags = gm(nativeFacial.clsGameplayTag, "GetSubTags", 0);
 nativeFacial.mtdCurveEvaluate = gm(nativeFacial.clsAnimCurve, "Evaluate", 1);
 nativeFacial.mtdCurveGetLength = gm(nativeFacial.clsAnimCurve, "get_length", 0);
 nativeFacial.mtdAnimatorGetCtrl = gm(nativeFacial.clsAnimator, "get_runtimeAnimatorController", 0);
 nativeFacial.mtdCtrlGetClips = gm(nativeFacial.clsRuntimeAnimCtrl, "get_animationClips", 0);
 nativeFacial.mtdAnimClipGetLen = gm(nativeFacial.clsAnimClip, "get_length", 0);
 nativeFacial.mtdAnimClipSample = gm(nativeFacial.clsAnimClip, "SampleAnimation", 2);
 nativeFacial.mtdAnimClipGetEvents = gm(nativeFacial.clsAnimClip, "get_events", 0);

 Log("NativeFacial contracts: rm=" + std::to_string(nativeFacial.clsResourceManager != nullptr) +
     " loader=" + std::to_string(nativeFacial.clsJsonAssetLoader != nullptr) +
     " tagSet=" + std::to_string(nativeFacial.clsTagConfigSet != nullptr) +
     " tag=" + std::to_string(nativeFacial.clsGameplayTag != nullptr) +
     " emoBeh=" + std::to_string(nativeFacial.clsCharEmotionBeh != nullptr) +
     " defTagPath=" + std::to_string(nativeFacial.mtdDefineGetAnimPathByTag != nullptr) +
     " curveEval=" + std::to_string(nativeFacial.mtdCurveEvaluate != nullptr) +
     " animClip=" + std::to_string(nativeFacial.clsAnimClip != nullptr) +
     " sample=" + std::to_string(nativeFacial.mtdAnimClipSample != nullptr));
 return nativeFacial.mtdCurveEvaluate != nullptr;
}

// ---- Generic managed array / List<T> element visitor (handles both reference and value-type elements) ----

struct NfCollectionView {
 const char* dataPtr = nullptr;
 void* elemClass = nullptr;
 int count = 0;
 int stride = 0;
 bool elemIsValueType = false;
};

bool NfOpenCollection(void* obj, NfCollectionView& view, int maxLen = 4096) {
 view = {};
 if (!obj || !nativeFacialIl2Cpp.EnsureLoaded()) return false;
 void* cls = NfSafeObjectGetClass(obj);
 if (!cls) return false;
 void* arrayObj = obj;
 int logicalCount = -1;

 const char* clsName = NfSafeClassGetName(cls);
 const bool isArray = clsName && std::strstr(clsName, "[]") != nullptr;
 if (!isArray) {
  // Try List<T>: _items + _size
  const int offItems = NfFieldOffset(cls, "_items");
  const int offSize = NfFieldOffset(cls, "_size");
  if (offItems < 16 || offSize < 16) return false;
  if (!SmcReadPointerAtRaw(obj, offItems, &arrayObj) || !arrayObj) return false;
  if (!NfReadInt32Raw(obj, offSize, &logicalCount) || logicalCount <= 0 || logicalCount > maxLen) return false;
  cls = NfSafeObjectGetClass(arrayObj);
  if (!cls) return false;
 }

 int32_t arrLen = 0;
 if (!NfReadInt32Raw(arrayObj, 0x18, &arrLen) || arrLen <= 0 || arrLen > maxLen) return false;
 if (logicalCount < 0) logicalCount = arrLen;
 logicalCount = std::min(logicalCount, arrLen);
 if (logicalCount <= 0) return false;

 void* elemCls = nativeFacialIl2Cpp.class_get_element_class(cls);
 if (!elemCls) return false;
 const bool isVal = NfSafeClassIsValueType(elemCls);
 int stride = sizeof(void*);
 if (isVal) {
  if (nativeFacialIl2Cpp.array_element_size) {
   stride = nativeFacialIl2Cpp.array_element_size(cls);
  }
  if (stride <= 0) {
   uint32_t align = 0;
   stride = smcIl2Cpp.class_value_size(elemCls, &align);
  }
  if (stride <= 0 || stride > 512) return false;
 }

 view.dataPtr = static_cast<const char*>(arrayObj) + 0x20;
 view.elemClass = elemCls;
 view.count = logicalCount;
 view.stride = stride;
 view.elemIsValueType = isVal;
 return true;
}

// Reads a field from either a boxed object pointer or an inline value-type pointer.
bool NfGetElementBase(const NfCollectionView& view, int index, const void*& outBase, int& outFieldShift) {
 outBase = nullptr;
 outFieldShift = 0;
 if (!view.dataPtr || index < 0 || index >= view.count) return false;
 const char* slot = view.dataPtr + static_cast<size_t>(index) * static_cast<size_t>(view.stride);
 if (view.elemIsValueType) {
  outBase = slot;
  outFieldShift = -0x10; // Unboxed struct: IL2CPP field offsets include the 16-byte Il2CppObject header.
  return true;
 }
 void* ptr = nullptr;
 if (!SmcCopyMemoryRaw(&ptr, slot, sizeof(void*)) || !ptr) return false;
 outBase = ptr;
 outFieldShift = 0;
 return true;
}

// ---- Curve / Pose extractors from SkeletalMorphAnimJsonData / SO / Emotion / Pose ----

void NfExtractCurveCollection(void* collectionObj, float& duration, std::vector<NativeFacialAnim::CurveTrack>& outCurves) {
 NfCollectionView view{};
 if (!NfOpenCollection(collectionObj, view, 512)) return;

 int offName = NfFieldOffset(view.elemClass, "ctrlName");
 if (offName < 0) offName = NfFieldOffset(view.elemClass, "_ctrlName");
 int offCurve = NfFieldOffset(view.elemClass, "curve");
 if (offCurve < 0) offCurve = NfFieldOffset(view.elemClass, "_curve");
 if (offName < 0 || offCurve < 0) return;

 const int sampleCount = (duration > 0.05f)
  ? std::clamp(static_cast<int>(std::ceil(duration * 30.f)) + 1, 2, 480)
  : 31;
 const float evalDuration = (duration > 0.05f) ? duration : 1.0f;

 for (int i = 0; i < view.count; ++i) {
  const void* elemBase = nullptr;
  int shift = 0;
  if (!NfGetElementBase(view, i, elemBase, shift)) continue;
  void* nameObj = nullptr;
  void* curveObj = nullptr;
  if (!SmcReadPointerAtRaw(elemBase, offName + shift, &nameObj) || !nameObj) continue;
  if (!SmcReadPointerAtRaw(elemBase, offCurve + shift, &curveObj) || !curveObj) continue;

  std::string ctrlName;
  if (!NfReadUtf8StringRaw(nameObj, ctrlName) || ctrlName.empty()) continue;

  NativeFacialAnim::CurveTrack track;
  track.ctrlName = std::move(ctrlName);
  track.samples.resize(static_cast<size_t>(sampleCount), 0.f);
  bool anyNonZero = false;
  for (int s = 0; s < sampleCount; ++s) {
   float t = (sampleCount > 1) ? (evalDuration * static_cast<float>(s) / static_cast<float>(sampleCount - 1)) : 0.f;
   void* args[]{&t};
   bool ok = false;
   void* boxed = NfInvoke(nativeFacial.mtdCurveEvaluate, curveObj, args, &ok);
   if (ok && boxed) {
    const void* unboxed = runtime->object_unbox(runtime->context, boxed);
    if (unboxed) {
     const float val = *static_cast<const float*>(unboxed);
     if (std::isfinite(val)) {
      track.samples[static_cast<size_t>(s)] = val;
      if (std::abs(val) > 1e-4f) anyNonZero = true;
     }
    }
   }
  }
  if (anyNonZero) outCurves.push_back(std::move(track));
 }
}

void NfExtractValueCollection(void* collectionObj, std::vector<NativeFacialAnim::CurveTrack>& outCurves) {
 NfCollectionView view{};
 if (!NfOpenCollection(collectionObj, view, 512)) return;

 int offName = NfFieldOffset(view.elemClass, "_ctrlName");
 if (offName < 0) offName = NfFieldOffset(view.elemClass, "ctrlName");
 int offVal = NfFieldOffset(view.elemClass, "_value");
 if (offVal < 0) offVal = NfFieldOffset(view.elemClass, "value");
 if (offName < 0 || offVal < 0) return;

 for (int i = 0; i < view.count; ++i) {
  const void* elemBase = nullptr;
  int shift = 0;
  if (!NfGetElementBase(view, i, elemBase, shift)) continue;
  void* nameObj = nullptr;
  float val = 0.f;
  if (!SmcReadPointerAtRaw(elemBase, offName + shift, &nameObj) || !nameObj) continue;
  if (!NfReadFloatRaw(elemBase, offVal + shift, &val) || std::abs(val) < 1e-4f) continue;

  std::string ctrlName;
  if (!NfReadUtf8StringRaw(nameObj, ctrlName) || ctrlName.empty()) continue;
  outCurves.push_back({std::move(ctrlName), {val}});
 }
}

bool NfExtractFromAnimObject(void* obj, float& outDuration, std::vector<NativeFacialAnim::CurveTrack>& outCurves) {
 if (!obj || !nativeFacial.mtdCurveEvaluate) return false;
 void* cls = NfSafeObjectGetClass(obj);
 if (!cls) return false;

 float dur = 0.f;
 int offDur = NfFieldOffset(cls, "duration");
 if (offDur < 0) offDur = NfFieldOffset(cls, "_duration");
 if (offDur >= 16) NfReadFloatRaw(obj, offDur, &dur);
 if (!std::isfinite(dur) || dur < 0.f || dur > 120.f) dur = 0.f;
 outDuration = dur;
 outCurves.clear();

 const char* fieldNames[]{
  "browCurveL", "browCurveR", "eyeCurveL", "eyeCurveR", "mouthCurve", "otherCurve",
  "_browCurveL", "_browCurveR", "_eyeCurveL", "_eyeCurveR", "_mouthCurve", "_otherCurve"
 };
 for (const char* fn : fieldNames) {
  const int off = NfFieldOffset(cls, fn);
  if (off < 16) continue;
  void* col = nullptr;
  if (SmcReadPointerAtRaw(obj, off, &col) && col) {
   NfExtractCurveCollection(col, outDuration, outCurves);
  }
 }
 if (outDuration <= 0.01f && !outCurves.empty()) outDuration = 1.0f;
 return !outCurves.empty();
}

bool NfExtractFromPoseObject(void* obj, std::vector<NativeFacialAnim::CurveTrack>& outCurves) {
 if (!obj) return false;
 void* cls = NfSafeObjectGetClass(obj);
 if (!cls) return false;

 // If this is a SkeletalMorphEmotionSO / EmotionJsonData / PoseSO, unwrap `_pose` or `pose` first!
 void* poseObj = obj;
 int offPose = NfFieldOffset(cls, "pose");
 if (offPose < 0) offPose = NfFieldOffset(cls, "_pose");
 if (offPose >= 16) {
  void* inner = nullptr;
  if (SmcReadPointerAtRaw(obj, offPose, &inner) && inner) {
   poseObj = inner;
   cls = NfSafeObjectGetClass(poseObj);
   if (!cls) return false;
  }
 }

 outCurves.clear();
 const char* fieldNames[]{
  "browValueL", "browValueR", "eyeValueL", "eyeValueR", "mouthValue", "otherValue",
  "_browValueL", "_browValueR", "_eyeValueL", "_eyeValueR", "_mouthValue", "_otherValue"
 };
 for (const char* fn : fieldNames) {
  const int off = NfFieldOffset(cls, fn);
  if (off < 16) continue;
  void* col = nullptr;
  if (SmcReadPointerAtRaw(poseObj, off, &col) && col) {
   NfExtractValueCollection(col, outCurves);
  }
 }
 return !outCurves.empty();
}

// ---- Registration & Catalog Organization ----

bool NfShouldAcceptMorphPath(std::string_view lowerPath) {
 if (lowerPath.empty()) return false;
 if (lowerPath.find("earmorph") != std::string_view::npos) return false;
 if (lowerPath.find("lip_sync") != std::string_view::npos || lowerPath.find("lipsync") != std::string_view::npos) return false;
 if (lowerPath.find("lipbase") != std::string_view::npos) return false;
 if (lowerPath.find("avatar_") != std::string_view::npos) return false;
 if (lowerPath.find("smallcar_") != std::string_view::npos) return false;
 if (lowerPath.find("emotion_facial") != std::string_view::npos || lowerPath.find("pose_facial") != std::string_view::npos) return false;
 if (lowerPath.find("facialmorph") != std::string_view::npos) return true;
 if (lowerPath.find("skeletalmorph") != std::string_view::npos &&
     (lowerPath.find("anim") != std::string_view::npos ||
      lowerPath.find("emotion") != std::string_view::npos ||
      lowerPath.find("pose") != std::string_view::npos)) return true;
 return false;
}

NativeFacialAnim::ClipKind NfClassifyKindFromPath(std::string_view lowerPath) {
 if (lowerPath.find("emotion") != std::string_view::npos) return NativeFacialAnim::ClipKind::Emotion;
 if (lowerPath.find("pose") != std::string_view::npos && lowerPath.find("anim") == std::string_view::npos) return NativeFacialAnim::ClipKind::Pose;
 return NativeFacialAnim::ClipKind::Animation;
}

std::string NfCanonicalClipKey(const std::string& rawName, const std::string& assetPath, const std::string& jsonPath, int64_t pathHash) {
 std::string src = !assetPath.empty() ? assetPath : (!jsonPath.empty() ? jsonPath : rawName);
 if (src.empty()) return pathHash != 0 ? ("hash:" + std::to_string(pathHash)) : std::string{};
 std::string low = NativeFacialAnim::ToLowerAscii(src);
 const size_t sl = low.find_last_of("/\\");
 if (sl != std::string::npos && sl + 1 < low.size()) low = low.substr(sl + 1);
 if (low.size() > 6 && low.substr(low.size() - 6) == ".asset") low.resize(low.size() - 6);
 else if (low.size() > 5 && low.substr(low.size() - 5) == ".json") low.resize(low.size() - 5);
 return low;
}

NativeFacialAnim::ClipEntry* NfRegisterCandidate(
 const std::string& rawName,
 const std::string& assetPath,
 const std::string& jsonPath,
 int64_t pathHash,
 NativeFacialAnim::ClipKind kind,
 const std::string& forcedCharId = {}) {
 const std::string keyBase = NfCanonicalClipKey(rawName, assetPath, jsonPath, pathHash);
 if (keyBase.empty()) return nullptr;

 auto it = nativeFacial.clipIndexById.find(keyBase);
 if (it != nativeFacial.clipIndexById.end()) {
  auto& existing = nativeFacial.clips[it->second];
  if (existing.assetPath.empty() && !assetPath.empty()) existing.assetPath = assetPath;
  if (existing.jsonPath.empty() && !jsonPath.empty()) existing.jsonPath = jsonPath;
  if (existing.pathHash == 0 && pathHash != 0) existing.pathHash = pathHash;
  if (existing.characterId == "__shared__" && !forcedCharId.empty() && forcedCharId != "__shared__") {
   existing.characterId = forcedCharId;
   existing.displayName = NativeFacialAnim::FormatClipDisplayName(existing.name, existing.characterId, existing.kind, existing.duration);
  }
  return &existing;
 }

 NativeFacialAnim::ClipEntry entry{};
 entry.id = keyBase;
 entry.name = !rawName.empty() ? rawName : (!assetPath.empty() ? assetPath : jsonPath);
 entry.assetPath = assetPath;
 entry.jsonPath = jsonPath;
 entry.pathHash = pathHash;
 entry.kind = kind;
 entry.characterId = !forcedCharId.empty() ? forcedCharId : NativeFacialAnim::IdentifyCharacterFromText(assetPath + " " + jsonPath + " " + rawName);
 entry.displayName = NativeFacialAnim::FormatClipDisplayName(entry.name, entry.characterId, entry.kind, entry.duration);

 const size_t idx = nativeFacial.clips.size();
 nativeFacial.clips.push_back(std::move(entry));
 nativeFacial.clipIndexById[keyBase] = idx;
 return &nativeFacial.clips[idx];
}

// ---- Pass 1A & 1B: Instant GameplayTagConfigSet + CharacterEmotionBehaviour scan ----

bool NfRegisterFromGameplayTag(int32_t tagId, const std::string& tagName, int forcedMorphType = 0) {
 if (tagName.empty()) return false;
 const std::string low = NativeFacialAnim::ToLowerAscii(tagName);
 if (low.find("earmorph") != std::string::npos ||
     low.find("lip_sync") != std::string::npos ||
     low.find("lipsync") != std::string::npos ||
     low.find("lipbase") != std::string::npos ||
     low.find("avatar") != std::string::npos) return false;

 // Must be a FacialMorph tag or explicitly referenced by CharacterEmotionBehaviour.
 const bool isFacialTag = (low.find("facialmorph") != std::string::npos) || (forcedMorphType >= 1 && forcedMorphType <= 3);
 if (!isFacialTag) return false;

 // Skip top-level category tags like "FacialMorph", "FacialMorph/Emotion", "FacialMorph/MorphAnimation".
 int slashCount = 0;
 for (char c : low) if (c == '/' || c == '.') ++slashCount;
 if (slashCount < 2) return false;
 const size_t lastSep = low.find_last_of("/.");
 const std::string leaf = (lastSep != std::string::npos && lastSep + 1 < low.size()) ? low.substr(lastSep + 1) : low;
 if (leaf == "facialmorph" || leaf == "emotion" || leaf == "morphanimation" || leaf == "morphanim" || leaf == "pose" || leaf == "anim" || leaf == "other") return false;

 NativeFacialAnim::ClipKind kind = NativeFacialAnim::ClipKind::Animation;
 if (forcedMorphType == 1) kind = NativeFacialAnim::ClipKind::Pose;
 else if (forcedMorphType == 2) kind = NativeFacialAnim::ClipKind::Emotion;
 else if (forcedMorphType == 3) kind = NativeFacialAnim::ClipKind::Animation;
 else if (low.find("/emotion/") != std::string::npos || low.find(".emotion.") != std::string::npos || low.find("emotion_") != std::string::npos) kind = NativeFacialAnim::ClipKind::Emotion;
 else if (low.find("/pose/") != std::string::npos || low.find(".pose.") != std::string::npos || low.find("pose_") != std::string::npos) kind = NativeFacialAnim::ClipKind::Pose;

 // Ensure valid GameplayTag tagId (request by name if not supplied).
 int32_t tid = tagId;
 if (tid == 0 && nativeFacial.mtdTagRequest && runtime && runtime->string_new) {
  Pins local;
  void* s = local.Keep(runtime->string_new(runtime->context, tagName.c_str()));
  if (s) {
   void* args[]{s};
   bool ok = false;
   void* boxed = local.Keep(NfInvoke(nativeFacial.mtdTagRequest, nullptr, args, &ok));
   const void* u = (ok && boxed) ? runtime->object_unbox(runtime->context, boxed) : nullptr;
   if (u) tid = *static_cast<const int32_t*>(u);
  }
 }

 std::string assetPath;
 int64_t pathHash = 0;
 if (tid != 0) {
  Pins local;
  void* mtdPath = (kind == NativeFacialAnim::ClipKind::Animation) ? nativeFacial.mtdDefineGetAnimPathByTag
   : (kind == NativeFacialAnim::ClipKind::Emotion ? nativeFacial.mtdDefineGetEmoPathByTag : nativeFacial.mtdDefineGetPosePathByTag);
  if (mtdPath) {
   int32_t argTid = tid;
   void* args[]{&argTid};
   bool ok = false;
   void* strObj = local.Keep(NfInvoke(mtdPath, nullptr, args, &ok));
   if (ok && strObj) NfReadUtf8StringRaw(strObj, assetPath);
  }
  void* mtdHash = (kind == NativeFacialAnim::ClipKind::Animation) ? nativeFacial.mtdDefineGetAnimHashByTag
   : (kind == NativeFacialAnim::ClipKind::Emotion ? nativeFacial.mtdDefineGetEmoHashByTag : nativeFacial.mtdDefineGetPoseHashByTag);
  if (mtdHash) {
   int32_t argTid = tid;
   void* args[]{&argTid};
   bool ok = false;
   void* boxed = local.Keep(NfInvoke(mtdHash, nullptr, args, &ok));
   const void* u = (ok && boxed) ? runtime->object_unbox(runtime->context, boxed) : nullptr;
   if (u) pathHash = *static_cast<const int64_t*>(u);
  }
 }

 std::string jsonPath;
 if (!assetPath.empty() && nativeFacial.mtdLoaderGetJsonPath && runtime && runtime->string_new) {
  Pins local;
  void* s = local.Keep(runtime->string_new(runtime->context, assetPath.c_str()));
  if (s) {
   void* args[]{s};
   bool ok = false;
   void* jObj = local.Keep(NfInvoke(nativeFacial.mtdLoaderGetJsonPath, nullptr, args, &ok));
   if (ok && jObj) NfReadUtf8StringRaw(jObj, jsonPath);
  }
 }

 // Use assetPath stem if available so it matches s_assetCache names cleanly; fallback to tagName.
 const std::string displayBase = !assetPath.empty() ? assetPath : tagName;
 if (!NfShouldAcceptMorphPath(NativeFacialAnim::ToLowerAscii(displayBase))) return false;
 return NfRegisterCandidate(displayBase, assetPath, jsonPath, pathHash, kind) != nullptr;
}

void NfWalkTagNode(void* nodeObj, int depth, int& totalNodes, int& facialHits, int& sampleLogged) {
 if (!NfLooksLikePtr(nodeObj) || depth > 14 || totalNodes > 60000) return;
 void* cls = NfSafeObjectGetClass(nodeObj);
 if (!cls) return;
 ++totalNodes;

 std::string tagName;
 const int offName = NfFieldOffset(cls, "tagName");
 if (offName >= 16) {
  void* ns = nullptr;
  if (SmcReadPointerAtRaw(nodeObj, offName, &ns) && ns) NfReadUtf8StringRaw(ns, tagName);
 }
 int32_t tagId = 0;
 const int offTag = NfFieldOffset(cls, "tag");
 if (offTag >= 16) NfReadInt32Raw(nodeObj, offTag, &tagId);

 // Check children (Dictionary<string, TagNode> or List<TagNode> / TagNode[])
 bool hasChildren = false;
 const int offChildren = NfFieldOffset(cls, "children");
 if (offChildren >= 16) {
  void* chObj = nullptr;
  if (SmcReadPointerAtRaw(nodeObj, offChildren, &chObj) && NfLooksLikePtr(chObj)) {
   void* chCls = NfSafeObjectGetClass(chObj);
   // Try Dictionary _entries + _count first
   const int offEntries = NfFieldOffset(chCls, "_entries");
   int offCount = NfFieldOffset(chCls, "_count");
   if (offCount < 0) offCount = NfFieldOffset(chCls, "count");
   void* entriesArr = nullptr;
   int32_t entryCount = 0;
   if (offEntries >= 16 && offCount >= 16 &&
       SmcReadPointerAtRaw(chObj, offEntries, &entriesArr) && entriesArr &&
       NfReadInt32Raw(chObj, offCount, &entryCount) && entryCount > 0) {
    NfCollectionView view{};
    if (NfOpenCollection(entriesArr, view, 8192)) {
     const int offVal = NfFieldOffset(view.elemClass, "value");
     const int offHc = NfFieldOffset(view.elemClass, "hashCode");
     const int n = std::min(view.count, entryCount);
     for (int i = 0; i < n && offVal >= 16; ++i) {
      const void* elem = nullptr;
      int shift = 0;
      if (!NfGetElementBase(view, i, elem, shift)) continue;
      if (offHc >= 16) {
       int32_t hc = 0;
       if (NfReadInt32Raw(elem, offHc + shift, &hc) && hc < 0) continue;
      }
      void* childNode = nullptr;
      if (SmcReadPointerAtRaw(elem, offVal + shift, &childNode) && NfLooksLikePtr(childNode)) {
       hasChildren = true;
       NfWalkTagNode(childNode, depth + 1, totalNodes, facialHits, sampleLogged);
      }
     }
    }
   } else {
    NfCollectionView view{};
    if (NfOpenCollection(chObj, view, 8192) && !view.elemIsValueType) {
     for (int i = 0; i < view.count; ++i) {
      const void* elem = nullptr;
      int shift = 0;
      if (NfGetElementBase(view, i, elem, shift) && NfLooksLikePtr(elem)) {
       hasChildren = true;
       NfWalkTagNode(const_cast<void*>(elem), depth + 1, totalNodes, facialHits, sampleLogged);
      }
     }
    }
   }
  }
 }

 if (!hasChildren && !tagName.empty()) {
  const std::string low = NativeFacialAnim::ToLowerAscii(tagName);
  if (low.find("facialmorph") != std::string::npos) {
   if (sampleLogged < 6) {
    ++sampleLogged;
    Log("NativeFacial tag sample[" + std::to_string(sampleLogged) + "]=" + tagName + " id=" + std::to_string(tagId));
   }
   if (NfRegisterFromGameplayTag(tagId, tagName, 0)) ++facialHits;
  }
 }
}

void NfScanGameplayTagRegistry(int& outHits) {
 outHits = 0;
 if (!nativeFacialIl2Cpp.EnsureLoaded()) return;

 Pins local;
 int totalNodes = 0;
 int sampleLogged = 0;

 // 1. Primary path: Query live GameplayTagManager directly via GameplayTag.RequestTag("FacialMorph...") -> GetTagNode() & GetSubTags().
 if (nativeFacial.mtdTagRequest && runtime && runtime->string_new) {
  static constexpr const char* kRootTags[]{
   "FacialMorph",
   "FacialMorph/MorphAnim",
   "FacialMorph/MorphAnimation",
   "FacialMorph/Emotion",
   "FacialMorph/Pose"
  };
  for (const char* rootName : kRootTags) {
   void* s = local.Keep(runtime->string_new(runtime->context, rootName));
   if (!s) continue;
   void* args[]{s};
   bool ok = false;
   void* boxed = local.Keep(NfInvoke(nativeFacial.mtdTagRequest, nullptr, args, &ok));
   const void* u = (ok && boxed) ? runtime->object_unbox(runtime->context, boxed) : nullptr;
   const int32_t rootTid = u ? *static_cast<const int32_t*>(u) : 0;
   if (rootTid == 0) continue;

   void* rootNode = nullptr;
   if (nativeFacial.mtdTagGetTagNode) {
    int32_t argTid = rootTid;
    rootNode = local.Keep(NfInvoke(nativeFacial.mtdTagGetTagNode, &argTid));
    if (NfLooksLikePtr(rootNode)) {
     NfWalkTagNode(rootNode, 0, totalNodes, outHits, sampleLogged);
    }
   }

   int subCount = 0;
   if (nativeFacial.mtdTagGetSubTags && nativeFacial.mtdTagGetName) {
    int32_t argTid = rootTid;
    void* subCol = local.Keep(NfInvoke(nativeFacial.mtdTagGetSubTags, &argTid));
    NfCollectionView view{};
    if (NfLooksLikePtr(subCol) && NfOpenCollection(subCol, view, 65536)) {
     subCount = view.count;
     const char* elemName = NfSafeClassGetName(view.elemClass);
     for (int i = 0; i < view.count; ++i) {
      const void* elem = nullptr;
      int shift = 0;
      if (!NfGetElementBase(view, i, elem, shift)) continue;
      int32_t tid = 0;
      std::string tagName;
      if (view.elemIsValueType) {
       if (NfReadInt32Raw(elem, 0, &tid) && tid != 0) {
        int32_t tArg = tid;
        void* ns = NfInvoke(nativeFacial.mtdTagGetName, &tArg);
        if (ns) NfReadUtf8StringRaw(ns, tagName);
       }
      } else if (elemName && std::strcmp(elemName, "String") == 0) {
       NfReadUtf8StringRaw(elem, tagName);
      } else {
       // TagNode reference element
       void* nc = NfSafeObjectGetClass(const_cast<void*>(elem));
       const int offN = NfFieldOffset(nc, "tagName");
       const int offT = NfFieldOffset(nc, "tag");
       if (offN >= 16) {
        void* ns = nullptr;
        if (SmcReadPointerAtRaw(elem, offN, &ns) && ns) NfReadUtf8StringRaw(ns, tagName);
       }
       if (offT >= 16) NfReadInt32Raw(elem, offT, &tid);
      }
      if (!tagName.empty()) {
       if (sampleLogged < 8) {
        ++sampleLogged;
        Log("NativeFacial subTag sample[" + std::to_string(sampleLogged) + "]=" + tagName + " id=" + std::to_string(tid));
       }
       if (NfRegisterFromGameplayTag(tid, tagName, 0)) ++outHits;
      }
     }
    }
   }
   Log("NativeFacial rootTag[" + std::string(rootName) + "]: tid=" + std::to_string(rootTid) +
       " node=" + std::to_string(rootNode != nullptr) +
       " subTags=" + std::to_string(subCount) +
       " hits=" + std::to_string(outHits));
  }
 }

 // 2. Fallback: GameplayTagConfigSet via property getters (get_sharedRoot / get_allTags / get_tagId2GameplayTag).
 if (outHits == 0 && nativeFacial.clsTagConfigSet) {
  void* cfgSet = nullptr;
  NfReadStaticPtr(nativeFacial.clsTagConfigSet, "s_latest", &cfgSet);
  if (cfgSet) cfgSet = local.Keep(cfgSet);
  if (!cfgSet && methods[ResourcesFindAll].resolved.method_info) {
   void* ilType = nativeFacialIl2Cpp.class_get_type(nativeFacial.clsTagConfigSet);
   void* sysType = ilType ? nativeFacialIl2Cpp.type_get_object(ilType) : nullptr;
   if (sysType) {
    void* args[]{sysType};
    void* arr = local.Keep(Call(ResourcesFindAll, nullptr, args));
    void* const* ptrs = nullptr;
    int len = 0;
    if (arr && SmcReadManagedArrayRaw(arr, &ptrs, &len, 64)) {
     for (int i = 0; i < len; ++i) {
      void* o = nullptr;
      if (SmcCopyMemoryRaw(&o, &ptrs[i], sizeof(void*)) && o && Living(o)) {
       cfgSet = local.Keep(o);
       break;
      }
     }
    }
   }
  }
  if (cfgSet) {
   void* setCls = NfSafeObjectGetClass(cfgSet);
   void* mtdRoot = NfSafeClassGetMethod(setCls, "get_sharedRoot", 0);
   void* rootNode = mtdRoot ? local.Keep(NfInvoke(mtdRoot, cfgSet)) : nullptr;
   if (NfLooksLikePtr(rootNode)) {
    NfWalkTagNode(rootNode, 0, totalNodes, outHits, sampleLogged);
   }
  }
 }

 Log("NativeFacial tag-registry scan: nodes=" + std::to_string(totalNodes) + " facialHits=" + std::to_string(outHits));
}

void NfScanCharacterEmotionBehaviours(int& outHits) {
 outHits = 0;
 if (!nativeFacial.clsCharEmotionBeh || !methods[ResourcesFindAll].resolved.method_info || !nativeFacialIl2Cpp.EnsureLoaded()) return;
 void* ilType = nativeFacialIl2Cpp.class_get_type(nativeFacial.clsCharEmotionBeh);
 void* sysType = ilType ? nativeFacialIl2Cpp.type_get_object(ilType) : nullptr;
 if (!sysType) return;

 Pins local;
 void* args[]{sysType};
 void* arr = local.Keep(Call(ResourcesFindAll, nullptr, args));
 if (!arr) return;
 void* const* ptrs = nullptr;
 int len = 0;
 if (!SmcReadManagedArrayRaw(arr, &ptrs, &len, 8192)) return;

 const int offMorphType = NfFieldOffset(nativeFacial.clsCharEmotionBeh, "_morphType");
 const int offEmoTag = NfFieldOffset(nativeFacial.clsCharEmotionBeh, "_emotionTag");
 int sampleLogged = 0;

 for (int i = 0; i < len; ++i) {
  void* obj = nullptr;
  if (!SmcCopyMemoryRaw(&obj, &ptrs[i], sizeof(void*)) || !obj || !Living(obj)) continue;
  int32_t mType = 0;
  if (offMorphType >= 16) NfReadInt32Raw(obj, offMorphType, &mType);
  int32_t tagId = 0;
  if (offEmoTag >= 16) NfReadInt32Raw(obj, offEmoTag, &tagId);
  if (tagId == 0 || !nativeFacial.mtdTagGetName) continue;

  int32_t argTid = tagId;
  void* sObj = NfInvoke(nativeFacial.mtdTagGetName, &argTid);
  std::string tagName;
  if (!sObj || !NfReadUtf8StringRaw(sObj, tagName) || tagName.empty()) continue;

  if (sampleLogged < 6) {
   ++sampleLogged;
   Log("NativeFacial emoBeh sample[" + std::to_string(sampleLogged) + "]=" + tagName + " mType=" + std::to_string(mType));
  }
  if (NfRegisterFromGameplayTag(tagId, tagName, mType)) ++outHits;
 }
 Log("NativeFacial emotion-behaviours scan: objects=" + std::to_string(len) + " hits=" + std::to_string(outHits));
}

// ---- Pass 1: Incremental RuntimeManifestBinary enumeration (zero-freeze, safe for ref AssetInfo*) ----

void NfReleaseManifestScan() {
 auto& ms = nativeFacial.manifestScan;
 if (runtime && runtime->gchandle_free) {
  if (ms.pinEnum) runtime->gchandle_free(runtime->context, ms.pinEnum);
  if (ms.pinManData) runtime->gchandle_free(runtime->context, ms.pinManData);
  if (ms.pinManifest) runtime->gchandle_free(runtime->context, ms.pinManifest);
  if (ms.pinRm) runtime->gchandle_free(runtime->context, ms.pinRm);
 }
 ms = {};
}

bool NfBeginManifestScan() {
 NfReleaseManifestScan();
 if (!nativeFacial.mtdRmGetInstance || !nativeFacialIl2Cpp.EnsureLoaded() || !runtime || !runtime->gchandle_new) return false;
 auto& ms = nativeFacial.manifestScan;

 void* rm = NfInvoke(nativeFacial.mtdRmGetInstance);
 if (!rm) { Log("NativeFacial manifest begin: rm null"); return false; }
 ms.pinRm = runtime->gchandle_new(runtime->context, rm, 1);

 void* rmCls = NfSafeObjectGetClass(rm);
 const int offManifest = NfFieldOffset(rmCls, "m_manifest");
 if (offManifest < 16) {
  Log("NativeFacial manifest begin: m_manifest not found on " + std::string(NfSafeClassGetName(rmCls) ? NfSafeClassGetName(rmCls) : "?"));
  NfReleaseManifestScan();
  return false;
 }
 void* manifest = nullptr;
 if (!SmcReadPointerAtRaw(rm, offManifest, &manifest) || !manifest) {
  Log("NativeFacial manifest begin: m_manifest null");
  NfReleaseManifestScan();
  return false;
 }
 ms.pinManifest = runtime->gchandle_new(runtime->context, manifest, 1);

 void* manCls = NfSafeObjectGetClass(manifest);
 const int offManData = NfFieldOffset(manCls, "m_manifestData");
 if (offManData < 16) {
  Log("NativeFacial manifest begin: m_manifestData not found");
  NfReleaseManifestScan();
  return false;
 }
 void* manData = nullptr;
 if (!SmcReadPointerAtRaw(manifest, offManData, &manData) || !manData) {
  Log("NativeFacial manifest begin: m_manifestData null");
  NfReleaseManifestScan();
  return false;
 }
 ms.pinManData = runtime->gchandle_new(runtime->context, manData, 1);

 void* mdCls = NfSafeObjectGetClass(manData);
 // Read memory-mapped manifest bounds and data base address for RefValue<RefCompressString> resolution.
 {
  const int offMmap = NfFieldOffset(mdCls, "m_address");
  const int offLen = NfFieldOffset(mdCls, "m_length");
  const int offData = NfFieldOffset(mdCls, "m_dataAddress");
  void* addrPtr = nullptr;
  void* dataPtr = nullptr;
  int64_t mmapLen = 0;
  if (offMmap >= 16) SmcReadPointerAtRaw(manData, offMmap, &addrPtr);
  if (offData >= 16) SmcReadPointerAtRaw(manData, offData, &dataPtr);
  if (offLen >= 16) NfReadInt64Raw(manData, offLen, &mmapLen);
  if (NfLooksLikePtr(addrPtr) && mmapLen > 0 && mmapLen < (2LL << 30)) {
   ms.mmapAddr = static_cast<const char*>(addrPtr);
   ms.mmapEnd = ms.mmapAddr + mmapLen;
  }
  if (NfLooksLikePtr(dataPtr)) {
   ms.dataAddr = static_cast<const char*>(dataPtr);
  }
 }
 void* fldDict = NfFindField(mdCls, "assetInfoDictionary", false);
 if (!fldDict) {
  Log("NativeFacial manifest begin: assetInfoDictionary not found");
  NfReleaseManifestScan();
  return false;
 }
 const int offDict = static_cast<int>(smcIl2Cpp.field_get_offset(fldDict));
 void* dictType = smcIl2Cpp.field_get_type(fldDict);
 void* dictCls = dictType ? smcIl2Cpp.class_from_type(dictType) : nullptr;
 if (!dictCls || offDict < 16) {
  NfReleaseManifestScan();
  return false;
 }

 void* mtdGetEnum = NfSafeClassGetMethod(dictCls, "GetEnumerator", 0);
 if (!mtdGetEnum) {
  NfReleaseManifestScan();
  return false;
 }
 const bool dictIsVal = NfSafeClassIsValueType(dictCls);
 void* dictSelf = nullptr;
 if (dictIsVal) {
  dictSelf = static_cast<char*>(manData) + offDict;
 } else {
  if (!SmcReadPointerAtRaw(manData, offDict, &dictSelf) || !dictSelf) {
   NfReleaseManifestScan();
   return false;
  }
 }

 // Read total capacity hint from RefMultiHashTable<K,V>.capacity if present.
 const int offCap = NfFieldOffset(dictCls, "capacity");
 if (offCap >= 16) {
  int32_t cap = 0;
  const int capShift = dictIsVal ? -0x10 : 0;
  if (NfReadInt32Raw(dictSelf, offCap + capShift, &cap) && cap > 0 && cap < 2000000) {
   ms.capacity = cap;
  }
 }

 bool ok = false;
 void* boxedEnum = NfInvoke(mtdGetEnum, dictSelf, nullptr, &ok);
 if (!ok || !boxedEnum) {
  Log("NativeFacial manifest begin: GetEnumerator failed");
  NfReleaseManifestScan();
  return false;
 }
 ms.pinEnum = runtime->gchandle_new(runtime->context, boxedEnum, 1);

 void* enumCls = NfSafeObjectGetClass(boxedEnum);
 if (!enumCls) {
  NfReleaseManifestScan();
  return false;
 }
 ms.mtdMoveNext = NfSafeClassGetMethod(enumCls, "MoveNext", 0);
 ms.mtdGetCurrent = NfSafeClassGetMethod(enumCls, "get_current", 0);
 if (!ms.mtdGetCurrent) ms.mtdGetCurrent = NfSafeClassGetMethod(enumCls, "get_Current", 0);
 if (!ms.mtdMoveNext || !ms.mtdGetCurrent) {
  Log("NativeFacial manifest begin: MoveNext/get_current missing");
  NfReleaseManifestScan();
  return false;
 }

 const bool enumIsVal = NfSafeClassIsValueType(enumCls);
 ms.enumSelf = enumIsVal ? runtime->object_unbox(runtime->context, boxedEnum) : boxedEnum;
 if (!ms.enumSelf) {
  NfReleaseManifestScan();
  return false;
 }

 // Resolve AssetInfo element class from get_current's return type (NEVER call object_get_class on ref T / T*!).
 void* elemCls = nullptr;
 bool retByRef = false;
 bool retIsPtr = false;
 if (nativeFacialIl2Cpp.method_get_return_type) {
  void* retType = nativeFacialIl2Cpp.method_get_return_type(ms.mtdGetCurrent);
  if (retType) {
   if (nativeFacialIl2Cpp.type_is_byref) retByRef = nativeFacialIl2Cpp.type_is_byref(retType);
   if (nativeFacialIl2Cpp.type_get_type) retIsPtr = (nativeFacialIl2Cpp.type_get_type(retType) == 0x0F);
   void* retCls = smcIl2Cpp.class_from_type(retType);
   elemCls = retCls;
   if (retIsPtr && retCls) {
    void* inner = nativeFacialIl2Cpp.class_get_element_class(retCls);
    if (inner) elemCls = inner;
   }
  }
 }
 if (!elemCls || !NfFindField(elemCls, "path", false)) {
  void* nestedAi = NfFindNestedClass(mdCls, "AssetInfo");
  if (nestedAi) elemCls = nestedAi;
 }
 if (!elemCls) {
  Log("NativeFacial manifest begin: AssetInfo class not resolved");
  NfReleaseManifestScan();
  return false;
 }

 void* pf = NfFindField(elemCls, "path", false);
 if (!pf) {
  Log("NativeFacial manifest begin: AssetInfo.path field missing");
  NfReleaseManifestScan();
  return false;
 }
 ms.offPath = static_cast<int>(smcIl2Cpp.field_get_offset(pf));
 void* pType = smcIl2Cpp.field_get_type(pf);
 void* pCls = pType ? smcIl2Cpp.class_from_type(pType) : nullptr;
 if (!pCls) {
  NfReleaseManifestScan();
  return false;
 }
 ms.pathIsVal = NfSafeClassIsValueType(pCls);
 const char* pClsName = NfSafeClassGetName(pCls);
 void* strCls = pCls;
 if (pClsName && std::strncmp(pClsName, "RefValue", 8) == 0) {
  ms.pathIsRefValue = true;
  const int offRvOff = NfFieldOffset(pCls, "offset");
  ms.refValueOffsetShift = (offRvOff >= 16) ? (offRvOff - 0x10) : 0;
  // Unwrap RefValue<T> -> T (RefCompressString or RefString) via GetValue/CastAddress return type.
  void* innerCls = nullptr;
  void* mtdRv = NfSafeClassGetMethod(pCls, "GetValue", 1);
  if (!mtdRv) mtdRv = NfSafeClassGetMethod(pCls, "CastAddress", 1);
  if (mtdRv && nativeFacialIl2Cpp.method_get_return_type) {
   void* rType = nativeFacialIl2Cpp.method_get_return_type(mtdRv);
   if (rType) {
    const int rEnum = nativeFacialIl2Cpp.type_get_type ? nativeFacialIl2Cpp.type_get_type(rType) : 0;
    void* rc = smcIl2Cpp.class_from_type(rType);
    if (rEnum == 0x0F && rc) {
     void* ec = nativeFacialIl2Cpp.class_get_element_class(rc);
     if (ec) rc = ec;
    }
    innerCls = rc;
   }
  }
  const char* inName = NfSafeClassGetName(innerCls);
  if (!inName || (std::strcmp(inName, "RefCompressString") != 0 && std::strcmp(inName, "RefString") != 0)) {
   innerCls = NfFindClass("Beyond.ManifestBinary", "RefCompressString");
  }
  if (!innerCls) {
   Log("NativeFacial manifest begin: RefCompressString class not found");
   NfReleaseManifestScan();
   return false;
  }
  strCls = innerCls;
  ms.mtdPathToStr = NfSafeClassGetMethod(strCls, "ToString", 0);
  if (!ms.mtdPathToStr || (!ms.dataAddr && !ms.mmapAddr)) {
   Log("NativeFacial manifest begin: RefValue inner ToString or mmap base missing");
   NfReleaseManifestScan();
   return false;
  }
 } else {
  // Guard against inheriting ValueType.ToString() on an unboxed struct.
  if (ms.pathIsVal && (!pClsName || (std::strcmp(pClsName, "RefCompressString") != 0 && std::strcmp(pClsName, "RefString") != 0))) {
   Log("NativeFacial manifest begin: unsupported value path type " + std::string(pClsName ? pClsName : "?"));
   NfReleaseManifestScan();
   return false;
  }
  ms.mtdPathToStr = NfSafeClassGetMethod(pCls, "ToString", 0);
  if (!ms.mtdPathToStr) {
   Log("NativeFacial manifest begin: path.ToString missing");
   NfReleaseManifestScan();
   return false;
  }
 }

 const bool elemIsVal = NfSafeClassIsValueType(elemCls);
 // RefEnumerator<AssetInfo>.get_current() returns `ref AssetInfo`, which il2cpp_runtime_invoke
 // delivers as a raw unboxed AssetInfo* (offset 0 = pathHashHead, so IL2CPP field offsets shift by -0x10).
 if (retByRef || retIsPtr) {
  ms.curIsBoxedVal = false;
  ms.curFieldShift = elemIsVal ? -0x10 : 0;
 } else if (elemIsVal) {
  ms.curIsBoxedVal = true;
  ms.curFieldShift = -0x10;
 } else {
  ms.curIsBoxedVal = false;
  ms.curFieldShift = 0;
 }

 ms.active = true;
 Log("NativeFacial manifest begin: elem=" + std::string(NfSafeClassGetName(elemCls) ? NfSafeClassGetName(elemCls) : "?") +
     " retByRef=" + std::to_string(retByRef) +
     " retIsPtr=" + std::to_string(retIsPtr) +
     " elemVal=" + std::to_string(elemIsVal) +
     " shift=" + std::to_string(ms.curFieldShift) +
     " offPath=" + std::to_string(ms.offPath) +
     " pathCls=" + std::string(pClsName ? pClsName : "?") +
     " strCls=" + std::string(NfSafeClassGetName(strCls) ? NfSafeClassGetName(strCls) : "?") +
     " refVal=" + std::to_string(ms.pathIsRefValue) +
     " hasData=" + std::to_string(ms.dataAddr != nullptr) +
     " hasMmap=" + std::to_string(ms.mmapAddr != nullptr) +
     " cap=" + std::to_string(ms.capacity));
 return true;
}

// Returns true when manifest enumeration is completely finished.
bool NfStepManifestScan(int maxBudgetMs = 5) {
 auto& ms = nativeFacial.manifestScan;
 if (!ms.active) return true;

 const ULONGLONG startTick = GetTickCount64();
 const int maxStepsPerSlice = 3000;
 bool done = false;

 auto tryDecodeRefStr = [&](const char* candPtr, std::string& outPath) -> bool {
  if (!NfLooksLikePtr(candPtr)) return false;
  if (ms.mmapAddr && ms.mmapEnd && (candPtr < ms.mmapAddr || candPtr + 8 > ms.mmapEnd)) return false;
  int32_t slen = 0;
  if (!NfReadInt32Raw(candPtr, 0, &slen) || slen <= 0 || slen > 4096) return false;
  bool ok = false;
  void* strObj = NfInvoke(ms.mtdPathToStr, const_cast<char*>(candPtr), nullptr, &ok);
  if (!ok || !strObj) return false;
  return NfReadUtf8StringRaw(strObj, outPath) && !outPath.empty();
 };

 for (int step = 0; step < maxStepsPerSlice; ++step) {
  if (ms.visited >= 500000) { done = true; break; }
  if ((step & 0x7F) == 0 && step > 0 && static_cast<int>(GetTickCount64() - startTick) >= maxBudgetMs) {
   break;
  }

  bool moveOk = false;
  void* boxedHas = NfInvoke(ms.mtdMoveNext, ms.enumSelf, nullptr, &moveOk);
  if (!moveOk || !boxedHas) { done = true; break; }
  const void* hasPtr = runtime->object_unbox(runtime->context, boxedHas);
  if (!hasPtr || !*static_cast<const bool*>(hasPtr)) { done = true; break; }

  bool curOk = false;
  void* curObj = NfInvoke(ms.mtdGetCurrent, ms.enumSelf, nullptr, &curOk);
  if (!curOk || !NfLooksLikePtr(curObj)) continue;
  ++ms.visited;

  void* rawBase = curObj;
  if (ms.curIsBoxedVal) {
   rawBase = runtime->object_unbox(runtime->context, curObj);
   if (!NfLooksLikePtr(rawBase)) continue;
  }

  const int effOff = ms.offPath + ms.curFieldShift;
  if (effOff < 0 || effOff > 512) { done = true; break; }

  std::string path;
  bool decoded = false;
  if (ms.pathIsRefValue) {
   int32_t relOff = -1;
   if (NfReadInt32Raw(rawBase, effOff + ms.refValueOffsetShift, &relOff) && relOff >= 0) {
    if (!ms.baseResolved) {
     if (ms.dataAddr && tryDecodeRefStr(ms.dataAddr + relOff, path)) {
      ms.strBaseAddr = ms.dataAddr;
      ms.baseResolved = true;
      decoded = true;
      Log("NativeFacial manifest base=m_dataAddress firstPath=" + path);
      ms.loggedFirstPath = true;
     } else if (ms.mmapAddr && tryDecodeRefStr(ms.mmapAddr + relOff, path)) {
      ms.strBaseAddr = ms.mmapAddr;
      ms.baseResolved = true;
      decoded = true;
      Log("NativeFacial manifest base=m_address firstPath=" + path);
      ms.loggedFirstPath = true;
     }
    } else if (ms.strBaseAddr) {
     decoded = tryDecodeRefStr(ms.strBaseAddr + relOff, path);
    }
   }
  } else {
   void* pathSelf = nullptr;
   if (ms.pathIsVal) {
    pathSelf = static_cast<char*>(rawBase) + effOff;
   } else {
    SmcReadPointerAtRaw(rawBase, effOff, &pathSelf);
   }
   if (NfLooksLikePtr(pathSelf)) {
    bool strOk = false;
    void* strObj = NfInvoke(ms.mtdPathToStr, pathSelf, nullptr, &strOk);
    if (strOk && strObj && NfReadUtf8StringRaw(strObj, path) && !path.empty()) {
     decoded = true;
    }
   }
  }

  if (!decoded) {
   ++ms.failStreak;
   if (ms.failStreak >= 5) {
    Log("NativeFacial manifest scan aborted after 5 consecutive decode failures (visited=" + std::to_string(ms.visited) + ")");
    done = true;
    break;
   }
   continue;
  }
  ms.failStreak = 0;

  if (!ms.loggedFirstPath) {
   ms.loggedFirstPath = true;
   Log("NativeFacial manifest firstPath=" + path);
  }

  const std::string low = NativeFacialAnim::ToLowerAscii(path);
  if (NfShouldAcceptMorphPath(low)) {
   const auto kind = NfClassifyKindFromPath(low);
   std::string jsonPath;
   if (nativeFacial.mtdLoaderGetJsonPath && runtime->string_new) {
    void* argStr = runtime->string_new(runtime->context, path.c_str());
    if (argStr) {
     void* jArgs[]{argStr};
     void* jObj = NfInvoke(nativeFacial.mtdLoaderGetJsonPath, nullptr, jArgs);
     if (jObj) NfReadUtf8StringRaw(jObj, jsonPath);
    }
   }
   if (NfRegisterCandidate(path, path, jsonPath, 0, kind)) ++ms.hits;
  } else if (ms.hits < 3 && (low.find("morph") != std::string::npos || low.find("emotion") != std::string::npos || low.find("facial") != std::string::npos)) {
   static int sampleLogged = 0;
   if (sampleLogged < 8) {
    ++sampleLogged;
    Log("NativeFacial manifest sample[" + std::to_string(sampleLogged) + "]=" + path);
   }
  }
 }

 if (!done) {
  if (ms.capacity > 0) {
   nativeFacial.status = "掃描資源清單中… " + std::to_string(ms.visited) + " / " + std::to_string(ms.capacity) +
    "（已找到 " + std::to_string(ms.hits) + " 個）";
  } else {
   nativeFacial.status = "掃描資源清單中… 已掃 " + std::to_string(ms.visited) +
    " 項（已找到 " + std::to_string(ms.hits) + " 個）";
  }
  return false;
 }

 Log("NativeFacial manifest scan done: visited=" + std::to_string(ms.visited) +
     " morphHits=" + std::to_string(ms.hits));
 NfReleaseManifestScan();
 return true;
}

// ---- Pass 2: Inspect loaded ScriptableObjects (SkeletalMorphAnimSO / EmotionSO / PoseSO / AnimationConfig) ----

void NfScanMontageMorphsFromConfig(void* cfgObj, const std::string& forcedCharId, int& outHits) {
 if (!cfgObj) return;
 void* cls = NfSafeObjectGetClass(cfgObj);
 if (!cls) return;

 auto inspectMontageCol = [&](const char* fieldName) {
  const int off = NfFieldOffset(cls, fieldName);
  if (off < 16) return;
  void* col = nullptr;
  if (!SmcReadPointerAtRaw(cfgObj, off, &col) || !col) return;
  NfCollectionView view{};
  if (!NfOpenCollection(col, view, 512)) return;

  const int offPlay = NfFieldOffset(view.elemClass, "_playMorph");
  const int offType = NfFieldOffset(view.elemClass, "_morphType");
  const int offPath = NfFieldOffset(view.elemClass, "_morphMotionPath");
  const int offHash = NfFieldOffset(view.elemClass, "_morphMotionPathHash");
  const int offObj = NfFieldOffset(view.elemClass, "_morphMotion");

  for (int i = 0; i < view.count; ++i) {
   const void* elem = nullptr;
   int shift = 0;
   if (!NfGetElementBase(view, i, elem, shift)) continue;
   if (offPlay >= 16) {
    bool play = false;
    if (SmcReadBooleanRaw(elem, offPlay + shift, &play) && !play) continue;
   }
   int32_t mType = 3; // SkMorphMotionType: 1=Pose, 2=Emotion, 3=Animation
   if (offType >= 16) NfReadInt32Raw(elem, offType + shift, &mType);
   auto kind = (mType == 1) ? NativeFacialAnim::ClipKind::Pose
    : (mType == 2 ? NativeFacialAnim::ClipKind::Emotion : NativeFacialAnim::ClipKind::Animation);

   std::string mPath;
   if (offPath >= 16) {
    void* ps = nullptr;
    if (SmcReadPointerAtRaw(elem, offPath + shift, &ps) && ps) NfReadUtf8StringRaw(ps, mPath);
   }
   int64_t mHash = 0;
   if (offHash >= 16) NfReadInt64Raw(elem, offHash + shift, &mHash);

   void* directObj = nullptr;
   if (offObj >= 16) SmcReadPointerAtRaw(elem, offObj + shift, &directObj);

   std::string name = mPath;
   if (name.empty() && directObj && Living(directObj)) name = ObjectName(directObj);
   if (name.empty() && mHash != 0) name = "morph_" + std::to_string(mHash);
   if (name.empty()) continue;

   auto* entry = NfRegisterCandidate(name, mPath, {}, mHash, kind, forcedCharId);
   if (entry) {
    ++outHits;
    if (directObj && !entry->loaded) {
     if (kind == NativeFacialAnim::ClipKind::Animation) {
      if (NfExtractFromAnimObject(directObj, entry->duration, entry->curves)) {
       entry->loaded = true;
       entry->displayName = NativeFacialAnim::FormatClipDisplayName(entry->name, entry->characterId, entry->kind, entry->duration);
      }
     } else if (NfExtractFromPoseObject(directObj, entry->curves)) {
      entry->loaded = true;
     }
    }
   }
  }
 };

 inspectMontageCol("_montages");
 inspectMontageCol("montages");

 // Also inspect extraData / _extraData (CharacterAnimExtraData -> hurtAnimConfigs, statePerformEntries -> skMorphMotionSetting)
 auto inspectExtra = [&](const char* extraField) {
  const int offEx = NfFieldOffset(cls, extraField);
  if (offEx < 16) return;
  void* exObj = nullptr;
  if (!SmcReadPointerAtRaw(cfgObj, offEx, &exObj) || !exObj) return;
  void* exCls = NfSafeObjectGetClass(exObj);
  if (!exCls) return;
  const char* listFields[]{"hurtAnimConfigs", "statePerformEntries", "moveAdditiveAnims"};
  for (const char* lf : listFields) {
   const int offL = NfFieldOffset(exCls, lf);
   if (offL < 16) continue;
   void* col = nullptr;
   if (!SmcReadPointerAtRaw(exObj, offL, &col) || !col) continue;
   NfCollectionView view{};
   if (!NfOpenCollection(col, view, 256)) continue;
   const int offMorph = NfFieldOffset(view.elemClass, "skMorphMotionSetting");
   if (offMorph < 16) continue;
   void* mFld = NfFindField(view.elemClass, "skMorphMotionSetting", false);
   void* mType = mFld ? smcIl2Cpp.field_get_type(mFld) : nullptr;
   void* mCls = mType ? smcIl2Cpp.class_from_type(mType) : nullptr;
   if (!mCls) continue;
   const bool mIsVal = NfSafeClassIsValueType(mCls);
   const int offMt = NfFieldOffset(mCls, "motionType");
   const int offMp = NfFieldOffset(mCls, "motionPath");
   const int offMh = NfFieldOffset(mCls, "motionAssetPathHash");
   for (int i = 0; i < view.count; ++i) {
    const void* elem = nullptr;
    int shift = 0;
    if (!NfGetElementBase(view, i, elem, shift)) continue;
    const void* mBase = nullptr;
    int mShift = 0;
    if (mIsVal) {
     mBase = static_cast<const char*>(elem) + offMorph + shift;
     mShift = -0x10;
    } else {
     void* p = nullptr;
     if (!SmcReadPointerAtRaw(elem, offMorph + shift, &p) || !p) continue;
     mBase = p;
    }
    int32_t mTypeVal = 3;
    if (offMt >= 16) NfReadInt32Raw(mBase, offMt + mShift, &mTypeVal);
    if (mTypeVal <= 0 || mTypeVal >= 4) continue;
    std::string mp;
    if (offMp >= 16) {
     void* ps = nullptr;
     if (SmcReadPointerAtRaw(mBase, offMp + mShift, &ps) && ps) NfReadUtf8StringRaw(ps, mp);
    }
    int64_t mh = 0;
    if (offMh >= 16) NfReadInt64Raw(mBase, offMh + mShift, &mh);
    if (mp.empty() && mh == 0) continue;
    auto kind = (mTypeVal == 1) ? NativeFacialAnim::ClipKind::Pose
     : (mTypeVal == 2 ? NativeFacialAnim::ClipKind::Emotion : NativeFacialAnim::ClipKind::Animation);
    if (NfRegisterCandidate(!mp.empty() ? mp : ("extra_morph_" + std::to_string(mh)), mp, {}, mh, kind, forcedCharId)) {
     ++outHits;
    }
   }
  }
 };
 inspectExtra("_extraData");
 inspectExtra("extraData");
}

void NfScanLoadedObjects(int& outHits) {
 outHits = 0;
 if (!methods[ResourcesFindAll].resolved.method_info || !nativeFacialIl2Cpp.EnsureLoaded()) return;

 auto scanType = [&](void* cls, NativeFacialAnim::ClipKind kind, bool isConfig) {
  if (!cls) return;
  void* ilType = nativeFacialIl2Cpp.class_get_type(cls);
  void* sysType = ilType ? nativeFacialIl2Cpp.type_get_object(ilType) : nullptr;
  if (!sysType) return;
  Pins local;
  void* args[]{sysType};
  void* arr = local.Keep(Call(ResourcesFindAll, nullptr, args));
  if (!arr) return;
  void* const* ptrs = nullptr;
  int len = 0;
  if (!SmcReadManagedArrayRaw(arr, &ptrs, &len, 4096)) return;
  for (int i = 0; i < len; ++i) {
   void* obj = nullptr;
   if (!SmcCopyMemoryRaw(&obj, &ptrs[i], sizeof(void*)) || !obj || !Living(obj)) continue;
   const std::string name = ObjectName(obj);
   if (name.empty()) continue;
   if (isConfig) {
    const std::string charId = NativeFacialAnim::IdentifyCharacterFromText(name);
    if (charId != "__shared__") NfScanMontageMorphsFromConfig(obj, charId, outHits);
    continue;
   }
   const std::string low = NativeFacialAnim::ToLowerAscii(name);
   if (low.find("earmorph") != std::string::npos || low.find("lipbase") != std::string::npos || low.find("lip_sync") != std::string::npos) continue;
   auto* entry = NfRegisterCandidate(name, {}, {}, 0, kind);
   if (entry && !entry->loaded) {
    if (kind == NativeFacialAnim::ClipKind::Animation) {
     if (NfExtractFromAnimObject(obj, entry->duration, entry->curves)) {
      entry->loaded = true;
      entry->displayName = NativeFacialAnim::FormatClipDisplayName(entry->name, entry->characterId, entry->kind, entry->duration);
      ++outHits;
     }
    } else if (NfExtractFromPoseObject(obj, entry->curves)) {
     entry->loaded = true;
     ++outHits;
    }
   }
  }
 };

 scanType(nativeFacial.clsAnimSO, NativeFacialAnim::ClipKind::Animation, false);
 scanType(nativeFacial.clsEmotionSO, NativeFacialAnim::ClipKind::Emotion, false);
 scanType(nativeFacial.clsPoseSO, NativeFacialAnim::ClipKind::Pose, false);
 scanType(nativeFacial.clsAnimConfig, NativeFacialAnim::ClipKind::Animation, true);

 // Also inspect SkeletalMorphJsonAssetLoader.s_assetCache (Dictionary<long/StringPathHash, ISkeletalMorphJsonAsset>)
 void* cacheDict = nullptr;
 if (NfReadStaticPtr(nativeFacial.clsJsonAssetLoader, "s_assetCache", &cacheDict) && cacheDict) {
  void* dictCls = NfSafeObjectGetClass(cacheDict);
  const int offEntries = NfFieldOffset(dictCls, "_entries");
  int offCount = NfFieldOffset(dictCls, "_count");
  if (offCount < 0) offCount = NfFieldOffset(dictCls, "count");
  void* entriesArr = nullptr;
  int32_t entryCount = 0;
  if (offEntries >= 16 && offCount >= 16 &&
      SmcReadPointerAtRaw(cacheDict, offEntries, &entriesArr) && entriesArr &&
      NfReadInt32Raw(cacheDict, offCount, &entryCount) && entryCount > 0) {
   NfCollectionView view{};
   if (NfOpenCollection(entriesArr, view, 4096)) {
    void* valFld = NfFindField(view.elemClass, "value", false);
    void* valType = valFld ? smcIl2Cpp.field_get_type(valFld) : nullptr;
    void* valTypeCls = valType ? smcIl2Cpp.class_from_type(valType) : nullptr;
    const bool valIsStruct = valTypeCls && NfSafeClassIsValueType(valTypeCls);
    const int offVal = NfFieldOffset(view.elemClass, "value");
    const int offHashCode = NfFieldOffset(view.elemClass, "hashCode");
    if (offVal >= 16 && !valIsStruct) {
     const int n = std::min(view.count, entryCount);
     for (int i = 0; i < n; ++i) {
      const void* elem = nullptr;
      int shift = 0;
      if (!NfGetElementBase(view, i, elem, shift)) continue;
      if (offHashCode >= 16) {
       int32_t hc = 0;
       if (NfReadInt32Raw(elem, offHashCode + shift, &hc) && hc < 0) continue;
      }
      void* valObj = nullptr;
      if (!SmcReadPointerAtRaw(elem, offVal + shift, &valObj) || !valObj) continue;
      void* vCls = NfSafeObjectGetClass(valObj);
      if (!vCls) continue;
      const char* vName = NfSafeClassGetName(vCls);
      if (!vName) continue;
      std::string assetName;
      const int offNm = NfFieldOffset(vCls, "name");
      if (offNm >= 16) {
       void* ns = nullptr;
       if (SmcReadPointerAtRaw(valObj, offNm, &ns) && ns) NfReadUtf8StringRaw(ns, assetName);
      }
      if (assetName.empty()) continue;
      const std::string low = NativeFacialAnim::ToLowerAscii(assetName);
      if (low.find("earmorph") != std::string::npos || low.find("lipbase") != std::string::npos || low.find("lip_sync") != std::string::npos) continue;

      if (std::strstr(vName, "AnimJsonData")) {
       auto* e = NfRegisterCandidate(assetName, {}, {}, 0, NativeFacialAnim::ClipKind::Animation);
       if (e && !e->loaded && NfExtractFromAnimObject(valObj, e->duration, e->curves)) {
        e->loaded = true;
        e->displayName = NativeFacialAnim::FormatClipDisplayName(e->name, e->characterId, e->kind, e->duration);
        ++outHits;
       }
      } else if (std::strstr(vName, "EmotionJsonData")) {
       auto* e = NfRegisterCandidate(assetName, {}, {}, 0, NativeFacialAnim::ClipKind::Emotion);
       if (e && !e->loaded && NfExtractFromPoseObject(valObj, e->curves)) {
        e->loaded = true;
        ++outHits;
       }
      } else if (std::strstr(vName, "PoseJsonData")) {
       auto* e = NfRegisterCandidate(assetName, {}, {}, 0, NativeFacialAnim::ClipKind::Pose);
       if (e && !e->loaded && NfExtractFromPoseObject(valObj, e->curves)) {
        e->loaded = true;
        ++outHits;
       }
      }
     }
    }
   }
  }
 }
 // Also inspect GameInstance.animationAssetManager.m_cachedAnimationConfigJson
 void* giInstance = nullptr;
 if (nativeFacial.clsGameInstance) {
  if (!NfReadStaticPtr(nativeFacial.clsGameInstance, "s_instance", &giInstance)) {
   void* mtdInst = NfSafeClassGetMethod(nativeFacial.clsGameInstance, "get_instance", 0);
   if (mtdInst) giInstance = NfInvoke(mtdInst);
  }
 }
 if (giInstance) {
  void* giCls = NfSafeObjectGetClass(giInstance);
  const int offAam = NfFieldOffset(giCls, "animationAssetManager");
  void* aam = nullptr;
  if (offAam >= 16 && SmcReadPointerAtRaw(giInstance, offAam, &aam) && aam) {
   void* aamCls = NfSafeObjectGetClass(aam);
   const int offCfgCache = NfFieldOffset(aamCls, "m_cachedAnimationConfigJson");
   void* cfgDict = nullptr;
   if (offCfgCache >= 16 && SmcReadPointerAtRaw(aam, offCfgCache, &cfgDict) && cfgDict) {
    void* dCls = NfSafeObjectGetClass(cfgDict);
    const int offEntries = NfFieldOffset(dCls, "_entries");
    int offCount = NfFieldOffset(dCls, "_count");
    if (offCount < 0) offCount = NfFieldOffset(dCls, "count");
    void* entriesArr = nullptr;
    int32_t entryCount = 0;
    if (offEntries >= 16 && offCount >= 16 &&
        SmcReadPointerAtRaw(cfgDict, offEntries, &entriesArr) && entriesArr &&
        NfReadInt32Raw(cfgDict, offCount, &entryCount) && entryCount > 0) {
     NfCollectionView view{};
     if (NfOpenCollection(entriesArr, view, 2048)) {
      void* valFld = NfFindField(view.elemClass, "value", false);
      void* valType = valFld ? smcIl2Cpp.field_get_type(valFld) : nullptr;
      void* valTypeCls = valType ? smcIl2Cpp.class_from_type(valType) : nullptr;
      const bool valIsStruct = valTypeCls && NfSafeClassIsValueType(valTypeCls);
      const int offVal = NfFieldOffset(view.elemClass, "value");
      const int offHashCode = NfFieldOffset(view.elemClass, "hashCode");
      const int n = std::min(view.count, entryCount);
      for (int i = 0; i < n && offVal >= 16 && !valIsStruct; ++i) {
       const void* elem = nullptr;
       int shift = 0;
       if (!NfGetElementBase(view, i, elem, shift)) continue;
       if (offHashCode >= 16) {
        int32_t hc = 0;
        if (NfReadInt32Raw(elem, offHashCode + shift, &hc) && hc < 0) continue;
       }
       void* cfgObj = nullptr;
       if (!SmcReadPointerAtRaw(elem, offVal + shift, &cfgObj) || !cfgObj) continue;
       void* cfgCls = NfSafeObjectGetClass(cfgObj);
       if (!cfgCls) continue;
       std::string ctrlPath;
       const int offCp = NfFieldOffset(cfgCls, "controllerPath");
       if (offCp >= 16) {
        void* cs = nullptr;
        if (SmcReadPointerAtRaw(cfgObj, offCp, &cs) && cs) NfReadUtf8StringRaw(cs, ctrlPath);
       }
       const std::string cid = NativeFacialAnim::IdentifyCharacterFromText(ctrlPath);
       NfScanMontageMorphsFromConfig(cfgObj, cid, outHits);
      }
     }
    }
   }
  }
 }

 Log("NativeFacial loaded-objects scan: hits=" + std::to_string(outHits));
}

// ---- Pass 3: Fast VFS JSON existence probe for standard per-character & shared SkeletalMorph paths ----

bool NfCheckJsonExists(const std::string& jsonPath) {
 if (!nativeFacial.mtdRmCheckExistsJson || !runtime || !runtime->string_new) return false;
 void* s = runtime->string_new(runtime->context, jsonPath.c_str());
 if (!s) return false;
 void* args[]{s};
 bool ok = false;
 void* boxed = NfInvoke(nativeFacial.mtdRmCheckExistsJson, nullptr, args, &ok);
 if (!ok || !boxed) return false;
 const void* u = runtime->object_unbox(runtime->context, boxed);
 return u && *static_cast<const bool*>(u);
}

void NfProbeStandardJsonPaths(int& outHits) {
 outHits = 0;
 if (!nativeFacial.mtdRmCheckExistsJson) return;

 // Auto-detect the exact path format ResourceManager.CheckExistsJson expects using known Endfield assets.
 const std::string probeTail = "SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_anim_hit_01";
 const std::string probeEmoTail = "SkeletalMorph/SkeletalMorphAnim/Emotion/data_facialmorph_emotion_normal01";
 const bool fmtFull   = NfCheckJsonExists("Data/Json/" + probeTail + ".json") || NfCheckJsonExists("Data/Json/" + probeEmoTail + ".json");
 const bool fmtRel    = NfCheckJsonExists(probeTail + ".json") || NfCheckJsonExists(probeEmoTail + ".json");
 const bool fmtNoExt  = NfCheckJsonExists(probeTail) || NfCheckJsonExists(probeEmoTail);
 const bool fmtFullNo = NfCheckJsonExists("Data/Json/" + probeTail) || NfCheckJsonExists("Data/Json/" + probeEmoTail);
 Log("NativeFacial CheckExistsJson format: full=" + std::to_string(fmtFull) +
     " rel=" + std::to_string(fmtRel) +
     " noExt=" + std::to_string(fmtNoExt) +
     " fullNoExt=" + std::to_string(fmtFullNo));

 std::string prefix = "Data/Json/";
 std::string suffix = ".json";
 if (fmtFull) { prefix = "Data/Json/"; suffix = ".json"; }
 else if (fmtRel) { prefix = ""; suffix = ".json"; }
 else if (fmtNoExt) { prefix = ""; suffix = ""; }
 else if (fmtFullNo) { prefix = "Data/Json/"; suffix = ""; }

 auto checkTail = [&](const std::string& tail, std::string& outJp) -> bool {
  outJp = prefix + tail + suffix;
  return NfCheckJsonExists(outJp);
 };

 // 1. Standard shared Emotion / Anim names from Endfield's Beyond.GEnums.EmotionType & common suffixes.
 static constexpr const char* kCommonEmotions[]{
  "normal01", "normal02", "happy", "happy01", "joy", "joy01", "ecstasy", "calm", "alert",
  "anticipation", "care", "fury", "anger", "angry", "angry01", "irritation", "hate", "disgust",
  "boredom", "grief", "melancholy", "sad", "sad01", "surprise", "surprise01", "confusion",
  "fear", "worry", "trust", "regret", "satisfaction", "gratitude", "sorry", "embarrassment",
  "shy", "shy01", "relief", "greeting", "thought", "terror", "weakness", "pain", "smile", "smile01"
 };
 for (const char* emo : kCommonEmotions) {
  std::string jp;
  if (checkTail(std::string("SkeletalMorph/SkeletalMorphAnim/Emotion/data_facialmorph_emotion_") + emo, jp)) {
   const std::string ap = std::string("Assets/Beyond/DynamicAssets/GameData/SkeletalMorph/SkeletalMorphAnim/Emotion/data_facialmorph_emotion_") + emo + ".asset";
   if (NfRegisterCandidate(std::string("data_facialmorph_emotion_") + emo, ap, "Data/Json/SkeletalMorph/SkeletalMorphAnim/Emotion/data_facialmorph_emotion_" + std::string(emo) + ".json", 0, NativeFacialAnim::ClipKind::Emotion, "__shared__")) {
    ++outHits;
   }
  }
 }

 static constexpr const char* kCommonAnims[]{
  "anim_hit_01", "hit_01", "blink_01", "blink01", "smile_01", "happy_01", "angry_01", "sad_01", "shy_01"
 };
 for (const char* an : kCommonAnims) {
  std::string jp;
  if (checkTail(std::string("SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_") + an, jp)) {
   const std::string ap = std::string("Assets/Beyond/DynamicAssets/GameData/SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_") + an + ".asset";
   if (NfRegisterCandidate(std::string("data_facialmorph_anim_") + an, ap, "Data/Json/SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_" + std::string(an) + ".json", 0, NativeFacialAnim::ClipKind::Animation, "__shared__")) {
    ++outHits;
   }
  }
 }

 // 2. Per-character facial animation probes across all known Endfield operators.
 static constexpr const char* kCharSuffixes[]{
  "sp_idle_01", "sp_idle_02", "sp_idle_03", "sp_idle_04",
  "spidle_01", "spidle_02", "spidle_03", "spidle_04",
  "idle_01", "idle_02", "idle_03", "idle_04",
  "show_01", "show_02", "show_03", "show_04",
  "gacha", "gacha_01", "ult", "ult_01", "skill_01", "skill_02",
  "photo_01", "photo_02", "photo_03", "photo_04",
  "emo_01", "emo_02", "emo_03", "emo_04"
 };
 for (const auto& [charId, label] : CharacterNames::All()) {
  (void)label;
  const std::string slug = NativeFacialAnim::CharacterSlug(charId);
  for (const char* suf : kCharSuffixes) {
   std::string jp;
   const std::string t1 = "SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_" + charId + "_" + suf;
   if (checkTail(t1, jp)) {
    const std::string ap = "Assets/Beyond/DynamicAssets/GameData/SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_" + charId + "_" + suf + ".asset";
    if (NfRegisterCandidate(charId + "_" + suf, ap, "Data/Json/" + t1 + ".json", 0, NativeFacialAnim::ClipKind::Animation, charId)) ++outHits;
   }
   if (slug.size() >= 4 && slug != charId) {
    const std::string t2 = "SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_" + slug + "_" + suf;
    if (checkTail(t2, jp)) {
     const std::string ap = "Assets/Beyond/DynamicAssets/GameData/SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_" + slug + "_" + suf + ".asset";
     if (NfRegisterCandidate(slug + "_" + suf, ap, "Data/Json/" + t2 + ".json", 0, NativeFacialAnim::ClipKind::Animation, charId)) ++outHits;
    }
   }
  }
 }
 Log("NativeFacial JSON probe scan: hits=" + std::to_string(outHits));
}

// ---- Pass 4: Load a single ClipEntry's curves on demand ----

// Unwraps ISkeletalMorphJsonAsyncHandle (CompletedHandle / JsonAsyncHandle<T>) via LoadImmediate() + get_result().
void* NfUnwrapAsyncHandle(void* obj) {
 if (!NfLooksLikePtr(obj)) return nullptr;
 void* cls = NfSafeObjectGetClass(obj);
 if (!cls) return obj;
 const char* cn = NfSafeClassGetName(cls);
 if (cn && (std::strstr(cn, "JsonData") || std::strstr(cn, "AnimSO") || std::strstr(cn, "EmotionSO") || std::strstr(cn, "PoseSO"))) {
  return obj;
 }
 void* mtdLoadImm = NfSafeClassGetMethod(cls, "LoadImmediate", 0);
 void* mtdGetRes = NfSafeClassGetMethod(cls, "get_result", 0);
 if (mtdLoadImm && mtdGetRes) {
  NfInvoke(mtdLoadImm, obj);
  void* res = NfInvoke(mtdGetRes, obj);
  if (NfLooksLikePtr(res)) return res;
  return nullptr;
 }
 return obj;
}

// ---- Unity Animator / AnimationClip Facial Scanner & Non-Destructive Sampler ----

bool NfShouldAcceptUnityClipName(const std::string& lowerName, bool fromCharacterAnimator) {
 if (lowerName.empty()) return false;
 // Reject obvious non-facial technical / locomotion / weapon / VFX noise.
 static constexpr const char* kReject[]{
  "weapon_", "vfx_", "fx_", "cam_", "camera_", "cloth_", "hair_", "skirt_", "wing_",
  "walk_", "run_", "sprint_", "jump_", "fall_", "climb_", "swim_", "dash_", "dodge_",
  "ladder", "rope", "zipline", "glide", "slide", "additive", "aim_", "foot_"
 };
 for (const char* r : kReject) {
  if (lowerName.find(r) != std::string::npos) return false;
 }
 // Accept clips likely to contain special idle, camera reaction, emotion, talk, show, or facial performance.
 static constexpr const char* kKeep[]{
  "idle", "relax", "react", "sp_", "_sp", "sp1", "sp2", "sp3", "special", "leisure",
  "face", "facial", "emo", "smile", "laugh", "angry", "sad", "shy", "worry", "think",
  "look", "turn", "show", "perform", "lobby", "charinfo", "gacha", "talk", "dialog",
  "cutscene", "greet", "victory", "pose", "sit", "sleep", "tired", "surprise"
 };
 for (const char* k : kKeep) {
  if (lowerName.find(k) != std::string::npos) return true;
 }
 // For clips directly attached to a live character Animator, allow non-combat clips too if not rejected above.
 if (fromCharacterAnimator && lowerName.find("attack") == std::string::npos &&
     lowerName.find("skill") == std::string::npos && lowerName.find("hit") == std::string::npos &&
     lowerName.find("blown") == std::string::npos && lowerName.find("dead") == std::string::npos) {
  return true;
 }
 return false;
}

void NfInspectAnimationClipEvents(void* clipObj, const std::string& forcedCharId) {
 if (!clipObj || !nativeFacial.mtdAnimClipGetEvents) return;
 Pins local;
 bool ok = false;
 void* evArr = local.Keep(NfInvoke(nativeFacial.mtdAnimClipGetEvents, clipObj, nullptr, &ok));
 if (!ok || !evArr) return;
 NfCollectionView view{};
 if (!NfOpenCollection(evArr, view, 256)) return;
 const int offStr = NfFieldOffset(view.elemClass, "m_StringParameter");
 const int offFn = NfFieldOffset(view.elemClass, "m_FunctionName");
 for (int i = 0; i < view.count; ++i) {
  const void* elem = nullptr;
  int shift = 0;
  if (!NfGetElementBase(view, i, elem, shift)) continue;
  std::string sp, fn;
  if (offStr >= 16) {
   void* s = nullptr;
   if (SmcReadPointerAtRaw(elem, offStr + shift, &s) && s) NfReadUtf8StringRaw(s, sp);
  }
  if (offFn >= 16) {
   void* s = nullptr;
   if (SmcReadPointerAtRaw(elem, offFn + shift, &s) && s) NfReadUtf8StringRaw(s, fn);
  }
  const std::string lowSp = NativeFacialAnim::ToLowerAscii(sp);
  if (lowSp.find("facialmorph") != std::string::npos || lowSp.find("emotion") != std::string::npos || lowSp.find("morph") != std::string::npos) {
   Log("NativeFacial AnimEvent morph ref: fn=" + fn + " param=" + sp + " char=" + forcedCharId);
   NfRegisterFromGameplayTag(0, sp, 0);
  }
 }
}

void NfScanAnimatorClips(int& outHits) {
 outHits = 0;
 if (!nativeFacial.clsAnimClip || !nativeFacial.mtdAnimClipGetLen || !nativeFacial.mtdAnimClipSample) return;
 if (!nativeFacial.clipPins) nativeFacial.clipPins = std::make_unique<Pins>();

 std::set<void*> seenClips;
 int totalSeen = 0;
 std::vector<std::string> sampleNames;

 auto considerClip = [&](void* clipObj, const std::string& forcedCharId, bool fromAnimator) {
  if (!clipObj || !Living(clipObj) || !seenClips.insert(clipObj).second) return;
  ++totalSeen;
  const std::string rawName = ObjectName(clipObj);
  if (rawName.empty()) return;
  const std::string low = NativeFacialAnim::ToLowerAscii(rawName);
  if (!NfShouldAcceptUnityClipName(low, fromAnimator)) return;

  float length = 0.f;
  bool ok = false;
  void* boxedLen = NfInvoke(nativeFacial.mtdAnimClipGetLen, clipObj, nullptr, &ok);
  const void* lenPtr = (ok && boxedLen) ? runtime->object_unbox(runtime->context, boxedLen) : nullptr;
  if (lenPtr) length = *static_cast<const float*>(lenPtr);
  if (!std::isfinite(length) || length < 0.05f || length > 120.f) return;

  std::string charId = forcedCharId;
  if (charId.empty() || charId == "__shared__") {
   charId = NativeFacialAnim::IdentifyCharacterFromText(rawName);
  }
  if (charId.empty() || charId == "__shared__") return; // Only register clips bound to an identifiable character.

  NfInspectAnimationClipEvents(clipObj, charId);

  const std::string regName = "uclip:" + charId + ":" + rawName;
  auto* entry = NfRegisterCandidate(regName, {}, {}, 0, NativeFacialAnim::ClipKind::UnityClip, charId);
  if (entry) {
   entry->name = rawName;
   entry->duration = length;
   entry->displayName = NativeFacialAnim::FormatClipDisplayName(rawName, entry->characterId, NativeFacialAnim::ClipKind::UnityClip, length);
   nativeFacial.clipPins->Keep(clipObj);
   nativeFacial.clipObjById[entry->id] = clipObj;
   ++outHits;
   if (sampleNames.size() < 20) sampleNames.push_back(charId + ":" + rawName + "(" + std::to_string(int(length * 10.f) / 10.f) + "s)");
  }
 };

 auto scanActorGo = [&](void* go, const std::string& charId) {
  if (!Living(go) || !animator.type_object || !nativeFacial.mtdAnimatorGetCtrl || !nativeFacial.mtdCtrlGetClips) return;
  Pins local;
  bool inactive = true;
  void* args[]{animator.type_object, &inactive};
  void* arr = local.Keep(Call(Components, go, args));
  int dim = 0, count = 0;
  void* lenArgs[]{&dim};
  if (!arr || !Value(Length, arr, count, lenArgs) || count <= 0 || count > 32) return;
  for (int i = 0; i < count; ++i) {
   void* iArgs[]{&i};
   void* anim = local.Keep(Call(Item, arr, iArgs));
   if (!Living(anim)) continue;
   bool ok = false;
   void* ctrl = local.Keep(NfInvoke(nativeFacial.mtdAnimatorGetCtrl, anim, nullptr, &ok));
   if (!ok || !Living(ctrl)) continue;
   void* clipsArr = local.Keep(NfInvoke(nativeFacial.mtdCtrlGetClips, ctrl, nullptr, &ok));
   if (!ok || !clipsArr) continue;
   NfCollectionView view{};
   if (!NfOpenCollection(clipsArr, view, 1024)) continue;
   for (int j = 0; j < view.count; ++j) {
    const void* elem = nullptr;
    int shift = 0;
    if (!NfGetElementBase(view, j, elem, shift)) continue;
    void* cObj = nullptr;
    if (view.elemIsValueType) continue;
    cObj = const_cast<void*>(elem);
    considerClip(cObj, charId, true);
   }
  }
 };

 // 1. Live controlled actor + all squad partners + spawned character.
 {
  Pins local;
  void* mainEnt = local.Keep(Call(Main));
  void* mainMod = mainEnt ? local.Keep(Call(Model, mainEnt)) : nullptr;
  void* mainGo = mainMod ? local.Keep(Call(ModelGo, mainMod)) : nullptr;
  if (Living(mainGo)) {
   scanActorGo(mainGo, Presets::Identity(ObjectName(mainGo)));
  }
  EachPartner(local, [&](void*, void* partnerGo, int) {
   if (Living(partnerGo)) {
    scanActorGo(partnerGo, Presets::Identity(ObjectName(partnerGo)));
   }
  });
 }

 // 2. All other loaded AnimationClips in memory (e.g. recently viewed / preloaded characters).
 if (methods[ResourcesFindAll].resolved.method_info && nativeFacialIl2Cpp.EnsureLoaded()) {
  void* ilType = nativeFacialIl2Cpp.class_get_type(nativeFacial.clsAnimClip);
  void* sysType = ilType ? nativeFacialIl2Cpp.type_get_object(ilType) : nullptr;
  if (sysType) {
   Pins local;
   void* args[]{sysType};
   void* arr = local.Keep(Call(ResourcesFindAll, nullptr, args));
   void* const* ptrs = nullptr;
   int len = 0;
   if (arr && SmcReadManagedArrayRaw(arr, &ptrs, &len, 16384)) {
    for (int i = 0; i < len; ++i) {
     void* obj = nullptr;
     if (SmcCopyMemoryRaw(&obj, &ptrs[i], sizeof(void*)) && obj) {
      considerClip(obj, {}, false);
     }
    }
   }
  }
 }

 std::string sampleStr;
 for (size_t i = 0; i < sampleNames.size(); ++i) {
  if (i) sampleStr += ", ";
  sampleStr += sampleNames[i];
 }
 Log("NativeFacial animClip scan: total=" + std::to_string(totalSeen) + " registered=" + std::to_string(outHits) +
     (sampleStr.empty() ? "" : (" samples=[" + sampleStr + "]")));
}

void* NfFindLiveCharacterGo(const std::string& charId, Pins& pins) {
 void* mainEnt = pins.Keep(Call(Main));
 void* mainMod = mainEnt ? pins.Keep(Call(Model, mainEnt)) : nullptr;
 void* mainGo = mainMod ? pins.Keep(Call(ModelGo, mainMod)) : nullptr;
 if (Living(mainGo) && Presets::Identity(ObjectName(mainGo)) == charId) return mainGo;
 void* found = nullptr;
 EachPartner(pins, [&](void*, void* go, int) {
  if (!found && Living(go) && Presets::Identity(ObjectName(go)) == charId) found = go;
 });
 if (found) return found;
 if (Living(ahegao.model)) return ahegao.model;
 return mainGo;
}

bool NfSampleUnityClipFacial(NativeFacialAnim::ClipEntry& clip) {
 auto itObj = nativeFacial.clipObjById.find(clip.id);
 if (itObj == nativeFacial.clipObjById.end() || !Living(itObj->second) || !nativeFacial.mtdAnimClipSample) {
  clip.loadFailed = true;
  return false;
 }
 void* clipObj = itObj->second;

 Pins local;
 void* targetGo = NfFindLiveCharacterGo(clip.characterId, local);
 if (!Living(targetGo)) {
  clip.loadFailed = true;
  return false;
 }
 void* rootTf = local.Keep(Call(GoTransform, targetGo));
 if (!Living(rootTf)) {
  clip.loadFailed = true;
  return false;
 }

 // Locate Bip001_Head and facial bones under targetGo.
 int headBudget = 4096;
 void* headTf = BreastFind(rootTf, "Bip001_Head", local, headBudget);
 if (!Living(headTf)) {
  clip.loadFailed = true;
  return false;
 }

 struct SavedTf {
  void* tf = nullptr;
  PoseMath::Vector3 pos{};
  PoseMath::Quaternion rot{};
  PoseMath::Vector3 scale{1.f, 1.f, 1.f};
  bool hasScale = false;
 };
 std::vector<SavedTf> savedAll;
 savedAll.reserve(512);
 auto snapshotTree = [&](auto&& self, void* tf, int depth) -> void {
  if (!Living(tf) || depth > 40 || savedAll.size() >= 1024) return;
  SavedTf st{};
  st.tf = tf;
  if (Value(LocalPosition, tf, st.pos) && Value(LocalRotation, tf, st.rot)) {
   st.hasScale = methods[LocalScale].resolved.method_info && methods[SetLocalScale].resolved.method_info &&
                 Value(LocalScale, tf, st.scale);
   savedAll.push_back(st);
  }
  int cnt = 0;
  if (!Value(ChildCount, tf, cnt) || cnt <= 0 || cnt > 512) return;
  for (int i = 0; i < cnt && savedAll.size() < 1024; ++i) {
   void* args[]{&i};
   void* ch = local.Keep(Call(Child, tf, args));
   if (ch) self(self, ch, depth + 1);
  }
 };
 snapshotTree(snapshotTree, rootTf, 0);
 if (savedAll.empty()) {
  clip.loadFailed = true;
  return false;
 }

 // Gather exact facial bones under headTf so intermediate containers, scales, and eyelashes never pollute measurements.
 enum class SampleBoneRole : uint8_t {
  None = 0,
  EyeLf,
  EyeRt,
  UpperLidCenter,
  LowerLidCenter,
  BrowIn,
  BrowMid,
  BrowOut,
  LipMup,
  LipMdn,
  LipCornerL,
  LipCornerR,
  ToothDn,
  Jaw,
  HeadNub
 };
 auto classifySampleBone = [](const std::string& low) -> SampleBoneRole {
  if (low == "eyelfjoint" || low == "l_eyeball_01_jnt") return SampleBoneRole::EyeLf;
  if (low == "eyertjoint" || low == "r_eyeball_01_jnt") return SampleBoneRole::EyeRt;
  if (low == "eyelf03joint" || low == "eyert03joint") return SampleBoneRole::UpperLidCenter;
  if (low == "eyelf07joint" || low == "eyert07joint") return SampleBoneRole::LowerLidCenter;
  if (low == "browlf01joint" || low == "browrt01joint" || low == "l_brow_01_jnt" || low == "r_brow_01_jnt") return SampleBoneRole::BrowIn;
  if (low == "browlf03joint" || low == "browrt03joint" || low == "l_brow_03_jnt" || low == "r_brow_03_jnt") return SampleBoneRole::BrowMid;
  if (low == "browlf05joint" || low == "browrt05joint" || low == "l_brow_05_jnt" || low == "r_brow_05_jnt") return SampleBoneRole::BrowOut;
  if (low == "lipmupjoint" || low == "lips_base_f_a_01_jnt") return SampleBoneRole::LipMup;
  if (low == "lipmdnjoint") return SampleBoneRole::LipMdn;
  if (low == "lipldn1joint" || low == "liplup1joint" || low == "lipl1joint") return SampleBoneRole::LipCornerL;
  if (low == "liprdn1joint" || low == "liprup1joint" || low == "lipr1joint") return SampleBoneRole::LipCornerR;
  if (low == "facemdtoothdnjoint") return SampleBoneRole::ToothDn;
  if (low == "jawjoint" || low == "jawdn_01_jnt") return SampleBoneRole::Jaw;
  if (low == "bip001_headnub") return SampleBoneRole::HeadNub;
  return SampleBoneRole::None;
 };
 struct SampleFaceBone {
  void* tf = nullptr;
  std::string lowerName;
  SampleBoneRole role = SampleBoneRole::None;
  bool isFacialTrack = false;
  bool isMouth = false;
  PoseMath::Vector3 basePosInHead{};
  PoseMath::Quaternion baseParentFromHead{};
  PoseMath::Quaternion baseParentToHead{};
  PoseMath::Vector3 parentScale{1.f, 1.f, 1.f};
  PoseMath::Vector3 baseLocalPos{};
  PoseMath::Quaternion baseRot{};
  PoseMath::Vector3 baseLocalScale{1.f, 1.f, 1.f};
  bool hasBase = false;
  bool hasLocalScale = false;
  NativeFacialAnim::BoneTrack track;
  float maxPosDev = 0.f;
  float maxRotSin = 0.f;
  float maxScaleDev = 0.f;
 };
 std::vector<SampleFaceBone> faceBones;
 std::set<std::string> seenFaceBoneNames;
 auto walkFace = [&](auto&& self, void* tf, int depth) -> void {
  if (!Living(tf) || depth > 10 || faceBones.size() >= 180) return;
  if (depth > 0) {
   const std::string low = NativeFacialAnim::ToLowerAscii(ObjectName(tf));
   const auto role = classifySampleBone(low);
   const bool facial = NativeFacialAnim::IsFacialBoneName(low);
   if ((role != SampleBoneRole::None || facial) && !seenFaceBoneNames.contains(low)) {
    seenFaceBoneNames.insert(low);
    SampleFaceBone sfb{};
    sfb.tf = tf;
    sfb.lowerName = low;
    sfb.role = role;
    sfb.isFacialTrack = facial;
    sfb.isMouth = NativeFacialAnim::IsMouthFacialBoneName(low);
    faceBones.push_back(std::move(sfb));
   }
  }
  int cnt = 0;
  if (!Value(ChildCount, tf, cnt) || cnt <= 0 || cnt > 256) return;
  for (int i = 0; i < cnt && faceBones.size() < 180; ++i) {
   void* args[]{&i};
   void* ch = local.Keep(Call(Child, tf, args));
   if (ch) self(self, ch, depth + 1);
  }
 };
 walkFace(walkFace, headTf, 0);

 auto restoreAllSaved = [&]() {
  for (const auto& st : savedAll) {
   if (!Living(st.tf)) continue;
   PoseMath::Vector3 p = st.pos;
   PoseMath::Quaternion r = st.rot;
   WriteValue(SetLocalPosition, st.tf, p);
   WriteValue(SetLocalRotation, st.tf, r);
   if (st.hasScale) {
    PoseMath::Vector3 sc = st.scale;
    WriteValue(SetLocalScale, st.tf, sc);
   }
  }
 };

 if (faceBones.empty()) {
  clip.loadFailed = true;
  return false;
 }

 // Establish the clip's own t = 0 neutral reference pose in Bip001_Head space (eliminating live SMC/idle bias).
 float tZero = 0.f;
 void* zeroArgs[]{targetGo, &tZero};
 bool zeroOk = false;
 NfInvoke(nativeFacial.mtdAnimClipSample, clipObj, zeroArgs, &zeroOk);
 if (!zeroOk) {
  restoreAllSaved();
  clip.loadFailed = true;
  return false;
 }

 const bool canReadScale = methods[LocalScale].resolved.method_info != nullptr;
 PoseMath::Vector3 eyeLfPos0{}, eyeRtPos0{}, lipMupPos0{}, lipMdnPos0{}, jawPos0{}, headNubPos0{};
 PoseMath::Vector3 upLidSum0{}, lowLidSum0{};
 int upLidCnt0 = 0, lowLidCnt0 = 0;
 bool hasEyeLf0 = false, hasEyeRt0 = false, hasLipMup0 = false, hasLipMdn0 = false, hasJaw0 = false, hasHeadNub0 = false;
 for (auto& fb : faceBones) {
  if (!ResolveBoneHeadSpace(fb.tf, headTf, fb.basePosInHead, fb.baseParentFromHead)) continue;
  if (!Value(LocalPosition, fb.tf, fb.baseLocalPos) || !PoseMath::Finite(fb.baseLocalPos)) continue;
  if (!Rotation(fb.tf, fb.baseRot)) continue;
  fb.baseParentToHead = PoseMath::Inverse(fb.baseParentFromHead);
  PoseMath::Normalize(fb.baseParentToHead);
  fb.parentScale = ResolveBoneParentScale(fb.tf, headTf);
  if (canReadScale && Value(LocalScale, fb.tf, fb.baseLocalScale) && PoseMath::Finite(fb.baseLocalScale)) {
   fb.hasLocalScale = true;
  }
  fb.hasBase = true;
  switch (fb.role) {
  case SampleBoneRole::EyeLf: eyeLfPos0 = fb.basePosInHead; hasEyeLf0 = true; break;
  case SampleBoneRole::EyeRt: eyeRtPos0 = fb.basePosInHead; hasEyeRt0 = true; break;
  case SampleBoneRole::LipMup: lipMupPos0 = fb.basePosInHead; hasLipMup0 = true; break;
  case SampleBoneRole::LipMdn: lipMdnPos0 = fb.basePosInHead; hasLipMdn0 = true; break;
  case SampleBoneRole::Jaw: jawPos0 = fb.basePosInHead; hasJaw0 = true; break;
  case SampleBoneRole::HeadNub: headNubPos0 = fb.basePosInHead; hasHeadNub0 = true; break;
  case SampleBoneRole::UpperLidCenter: upLidSum0 = AhegaoExpression::Add(upLidSum0, fb.basePosInHead); ++upLidCnt0; break;
  case SampleBoneRole::LowerLidCenter: lowLidSum0 = AhegaoExpression::Add(lowLidSum0, fb.basePosInHead); ++lowLidCnt0; break;
  default: break;
  }
 }

 // Build exact calibrated HeadFrame directly from targetGo's t = 0 sampled pose.
 AhegaoExpression::HeadFrame hf{};
 if (hasEyeLf0 && hasEyeRt0 && (hasLipMup0 || hasLipMdn0 || hasJaw0)) {
  const PoseMath::Vector3 anchor0 = hasLipMup0 ? lipMupPos0 : (hasLipMdn0 ? lipMdnPos0 : jawPos0);
  const PoseMath::Vector3 upHint = (hasHeadNub0 && AhegaoExpression::Length(headNubPos0) > 0.05f)
   ? headNubPos0
   : PoseMath::Vector3{-1.f, 0.f, 0.f};
  hf = AhegaoExpression::ComputeHeadFrame(eyeLfPos0, eyeRtPos0, anchor0, upHint);
 }
 if (!hf.valid) {
  if (targetGo == ahegao.model && ahegao.head == headTf && ahegao.frame.valid) {
   hf = ahegao.frame;
  } else {
   hf.up = {-1.f, 0.f, 0.f};
   hf.forward = {0.f, 1.f, 0.f};
   hf.right = {0.f, 0.f, -1.f};
   hf.eyeScale = 1.f;
   hf.valid = true;
  }
 }
 const float srcHand = (AhegaoExpression::Dot(AhegaoExpression::Cross(hf.right, hf.up), hf.forward) >= 0.f) ? 1.f : -1.f;
 const float eyeScale = std::clamp(hf.eyeScale, 0.70f, 1.45f);
 float mouthScale = eyeScale;
 if (hasEyeLf0 && hasEyeRt0 && (hasLipMup0 || hasLipMdn0)) {
  const auto midEyes0 = AhegaoExpression::Scale(AhegaoExpression::Add(eyeLfPos0, eyeRtPos0), 0.5f);
  const auto mouthCtr0 = (hasLipMup0 && hasLipMdn0)
   ? AhegaoExpression::Scale(AhegaoExpression::Add(lipMupPos0, lipMdnPos0), 0.5f)
   : (hasLipMup0 ? lipMupPos0 : lipMdnPos0);
  const float eyeToMouth = AhegaoExpression::Length(AhegaoExpression::Subtract(midEyes0, mouthCtr0));
  if (std::isfinite(eyeToMouth) && eyeToMouth > 0.02f && eyeToMouth < 0.25f) {
   const float emScale = eyeToMouth / AhegaoExpression::ReferenceEyeToMouth;
   mouthScale = std::clamp(0.5f * (eyeScale + emScale), 0.70f, 1.45f);
  }
 }
 float lidGapMm = 21.0f;
 if (upLidCnt0 > 0 && lowLidCnt0 > 0) {
  const auto upAvg = AhegaoExpression::Scale(upLidSum0, 1.f / static_cast<float>(upLidCnt0));
  const auto lowAvg = AhegaoExpression::Scale(lowLidSum0, 1.f / static_cast<float>(lowLidCnt0));
  const float g = AhegaoExpression::Dot(AhegaoExpression::Subtract(upAvg, lowAvg), hf.up) * 1000.f / eyeScale;
  if (std::isfinite(g) && g >= 12.f && g <= 40.f) lidGapMm = g;
 }
 const float closeDenomMm = std::clamp(lidGapMm * 0.72f, 10.f, 20.f);
 const PoseMath::Vector3 jawOpenAxis = AhegaoExpression::Cross(hf.up, hf.forward);

 constexpr int kSamples = 33;
 const float dur = std::max(0.1f, clip.duration);
 for (auto& fb : faceBones) {
  if (fb.hasBase && fb.isFacialTrack) {
   fb.track.boneNameLower = fb.lowerName;
   fb.track.isMouth = fb.isMouth;
   fb.track.samples.assign(kSamples, NativeFacialAnim::BoneKeySample{});
  }
 }
 std::vector<float> trEyeClose(kSamples, 0.f), trEyeSmile(kSamples, 0.f);
 std::vector<float> trGazeUp(kSamples, 0.f), trGazeDown(kSamples, 0.f), trGazeCross(kSamples, 0.f);
 std::vector<float> trBrowUp(kSamples, 0.f), trBrowDown(kSamples, 0.f), trBrowAngry(kSamples, 0.f), trBrowSad(kSamples, 0.f);
 std::vector<float> trMouthUp(kSamples, 0.f), trMouthDn(kSamples, 0.f), trCornerUp(kSamples, 0.f), trCornerWide(kSamples, 0.f);
 std::vector<float> trMouthFwd(kSamples, 0.f), trTeethUp(kSamples, 0.f), trJawDeg(kSamples, 0.f);

 float lidMin = 0.f, lidMax = 0.f, browMin = 0.f, browMax = 0.f, mouthMin = 0.f, mouthMax = 0.f;
 float gazeMin = 0.f, gazeMax = 0.f, jawMin = 0.f, jawMax = 0.f;
 float peakClose = 0.f, peakMDn = 0.f, peakCUp = 0.f, peakTeeth = 0.f, peakJaw = 0.f;

 for (int s = 0; s < kSamples; ++s) {
  float t = dur * static_cast<float>(s) / static_cast<float>(kSamples - 1);
  if (s > 0) {
   void* sampleArgs[]{targetGo, &t};
   bool ok = false;
   NfInvoke(nativeFacial.mtdAnimClipSample, clipObj, sampleArgs, &ok);
   if (!ok) continue;
  }

  float lidDropSum = 0.f, lowLidUpSum = 0.f;
  int lidDropCnt = 0, lowLidCnt = 0;
  float eyePitchSum = 0.f, eyeInwardSum = 0.f;
  int eyeGazeCnt = 0;
  float browInUp = 0.f, browMidUp = 0.f, browOutUp = 0.f;
  int browInCnt = 0, browMidCnt = 0, browOutCnt = 0;
  float mUpSum = 0.f, mDnSum = 0.f, cUpSum = 0.f, cWideSum = 0.f, mFwdSum = 0.f, teethSum = 0.f, jawDeg = 0.f;
  int mUpCnt = 0, mDnCnt = 0, cCnt = 0, mFwdCnt = 0, teethCnt = 0;

  const size_t idx = static_cast<size_t>(s);
  for (auto& fb : faceBones) {
   if (!fb.hasBase) continue;

   // 1. Capture exact local-only delta into canonical HeadFrame space for 1:1 per-bone replay (no parent double-counting!).
   if (fb.isFacialTrack && idx < fb.track.samples.size()) {
    auto& ks = fb.track.samples[idx];
    const float bScale = fb.isMouth ? mouthScale : eyeScale;
    PoseMath::Vector3 curLp{};
    if (Value(LocalPosition, fb.tf, curLp) && PoseMath::Finite(curLp)) {
     const PoseMath::Vector3 dpLocal{
      (curLp.x - fb.baseLocalPos.x) * fb.parentScale.x,
      (curLp.y - fb.baseLocalPos.y) * fb.parentScale.y,
      (curLp.z - fb.baseLocalPos.z) * fb.parentScale.z
     };
     const PoseMath::Vector3 dpHeadLocal = PoseMath::Rotate(fb.baseParentToHead, dpLocal);
     const PoseMath::Vector3 dpCanon{
      AhegaoExpression::Dot(dpHeadLocal, hf.right) / bScale,
      AhegaoExpression::Dot(dpHeadLocal, hf.up) / bScale,
      AhegaoExpression::Dot(dpHeadLocal, hf.forward) / bScale
     };
     const float len = AhegaoExpression::Length(dpCanon);
     if (std::isfinite(len) && len < 0.15f) {
      ks.dpCanon = dpCanon;
      fb.maxPosDev = std::max(fb.maxPosDev, len);
     }
    }
    PoseMath::Quaternion curLr{};
    if (Rotation(fb.tf, curLr)) {
     auto dLocal = PoseMath::Multiply(curLr, PoseMath::Inverse(fb.baseRot));
     auto dHead = PoseMath::Multiply(PoseMath::Multiply(fb.baseParentToHead, dLocal), fb.baseParentFromHead);
     if (PoseMath::Normalize(dHead)) {
      if (dHead.w < 0.f) { dHead.x = -dHead.x; dHead.y = -dHead.y; dHead.z = -dHead.z; dHead.w = -dHead.w; }
      const PoseMath::Vector3 v{dHead.x, dHead.y, dHead.z};
      PoseMath::Quaternion dqCanon{
       AhegaoExpression::Dot(v, hf.right) * srcHand,
       AhegaoExpression::Dot(v, hf.up) * srcHand,
       AhegaoExpression::Dot(v, hf.forward) * srcHand,
       dHead.w
      };
      if (PoseMath::Normalize(dqCanon)) {
       ks.dqCanon = dqCanon;
       const float sinHalf = std::sqrt(dqCanon.x * dqCanon.x + dqCanon.y * dqCanon.y + dqCanon.z * dqCanon.z);
       fb.maxRotSin = std::max(fb.maxRotSin, sinHalf);
      }
     }
    }
    if (fb.hasLocalScale) {
     PoseMath::Vector3 curSc{1.f, 1.f, 1.f};
     if (Value(LocalScale, fb.tf, curSc) && PoseMath::Finite(curSc)) {
      auto ratio = [](float c, float b) {
       return std::abs(b) > 1e-4f ? std::clamp(c / b, 0.05f, 3.0f) : 1.f;
      };
      ks.scaleRatio = {
       ratio(curSc.x, fb.baseLocalScale.x),
       ratio(curSc.y, fb.baseLocalScale.y),
       ratio(curSc.z, fb.baseLocalScale.z)
      };
      fb.maxScaleDev = std::max({
       fb.maxScaleDev,
       std::abs(ks.scaleRatio.x - 1.f),
       std::abs(ks.scaleRatio.y - 1.f),
       std::abs(ks.scaleRatio.z - 1.f)
      });
     }
    }
   }

   // 2. Also accumulate Studio summary channels for the key landmark bones.
   if (fb.role == SampleBoneRole::None || fb.role == SampleBoneRole::HeadNub) continue;
   PoseMath::Vector3 curPosInHead{};
   PoseMath::Quaternion curParentFromHead{};
   if (!ResolveBoneHeadSpace(fb.tf, headTf, curPosInHead, curParentFromHead)) continue;

   const PoseMath::Vector3 dpHead = AhegaoExpression::Subtract(curPosInHead, fb.basePosInHead);
   const bool isMouthRole = (fb.role == SampleBoneRole::LipMup || fb.role == SampleBoneRole::LipMdn ||
                             fb.role == SampleBoneRole::LipCornerL || fb.role == SampleBoneRole::LipCornerR ||
                             fb.role == SampleBoneRole::ToothDn || fb.role == SampleBoneRole::Jaw);
   const float invScale = 1000.f / (isMouthRole ? mouthScale : eyeScale);
   const float upMm = AhegaoExpression::Dot(dpHead, hf.up) * invScale;
   const float rightMm = AhegaoExpression::Dot(dpHead, hf.right) * invScale;
   const float fwdMm = AhegaoExpression::Dot(dpHead, hf.forward) * invScale;

   switch (fb.role) {
   case SampleBoneRole::UpperLidCenter:
    lidDropSum += -upMm; ++lidDropCnt;
    lidMin = std::min(lidMin, upMm); lidMax = std::max(lidMax, upMm);
    break;
   case SampleBoneRole::LowerLidCenter:
    lowLidUpSum += upMm; ++lowLidCnt;
    lidMin = std::min(lidMin, upMm); lidMax = std::max(lidMax, upMm);
    break;
   case SampleBoneRole::EyeLf:
   case SampleBoneRole::EyeRt: {
    PoseMath::Quaternion curRot{};
    if (Rotation(fb.tf, curRot)) {
     auto dLocal = PoseMath::Multiply(curRot, PoseMath::Inverse(fb.baseRot));
     auto parentToHead = PoseMath::Inverse(curParentFromHead);
     auto dHead = PoseMath::Multiply(PoseMath::Multiply(parentToHead, dLocal), curParentFromHead);
     if (PoseMath::Normalize(dHead)) {
      const auto fNew = PoseMath::Rotate(dHead, hf.forward);
      const float pitchDeg = std::asin(std::clamp(AhegaoExpression::Dot(fNew, hf.up), -1.f, 1.f)) * AhegaoExpression::RadiansToDegrees;
      const float inwardSign = (fb.role == SampleBoneRole::EyeLf) ? 1.f : -1.f;
      const float inwardDeg = std::asin(std::clamp(inwardSign * AhegaoExpression::Dot(fNew, hf.right), -1.f, 1.f)) * AhegaoExpression::RadiansToDegrees;
      if (std::isfinite(pitchDeg) && std::isfinite(inwardDeg) && std::abs(pitchDeg) < 40.f && std::abs(inwardDeg) < 40.f) {
       eyePitchSum += pitchDeg;
       eyeInwardSum += inwardDeg;
       ++eyeGazeCnt;
       gazeMin = std::min(gazeMin, pitchDeg); gazeMax = std::max(gazeMax, pitchDeg);
      }
     }
    }
    break;
   }
   case SampleBoneRole::BrowIn:
    browInUp += upMm; ++browInCnt;
    browMin = std::min(browMin, upMm); browMax = std::max(browMax, upMm);
    break;
   case SampleBoneRole::BrowMid:
    browMidUp += upMm; ++browMidCnt;
    browMin = std::min(browMin, upMm); browMax = std::max(browMax, upMm);
    break;
   case SampleBoneRole::BrowOut:
    browOutUp += upMm; ++browOutCnt;
    browMin = std::min(browMin, upMm); browMax = std::max(browMax, upMm);
    break;
   case SampleBoneRole::LipMup:
    mUpSum += upMm; ++mUpCnt;
    mFwdSum += fwdMm; ++mFwdCnt;
    mouthMin = std::min(mouthMin, upMm); mouthMax = std::max(mouthMax, upMm);
    break;
   case SampleBoneRole::LipMdn:
    mDnSum += upMm; ++mDnCnt;
    mFwdSum += fwdMm; ++mFwdCnt;
    mouthMin = std::min(mouthMin, upMm); mouthMax = std::max(mouthMax, upMm);
    break;
   case SampleBoneRole::LipCornerL:
    cUpSum += upMm; cWideSum += -rightMm; ++cCnt;
    mouthMin = std::min({mouthMin, upMm, -rightMm}); mouthMax = std::max({mouthMax, upMm, -rightMm});
    break;
   case SampleBoneRole::LipCornerR:
    cUpSum += upMm; cWideSum += rightMm; ++cCnt;
    mouthMin = std::min({mouthMin, upMm, rightMm}); mouthMax = std::max({mouthMax, upMm, rightMm});
    break;
   case SampleBoneRole::ToothDn:
    teethSum += upMm; ++teethCnt;
    mouthMin = std::min(mouthMin, upMm); mouthMax = std::max(mouthMax, upMm);
    break;
   case SampleBoneRole::Jaw: {
    PoseMath::Quaternion curRot{};
    if (Rotation(fb.tf, curRot)) {
     auto dLocal = PoseMath::Multiply(curRot, PoseMath::Inverse(fb.baseRot));
     auto parentToHead = PoseMath::Inverse(curParentFromHead);
     auto dHead = PoseMath::Multiply(PoseMath::Multiply(parentToHead, dLocal), curParentFromHead);
     if (PoseMath::Normalize(dHead)) {
      if (dHead.w < 0.f) { dHead.x = -dHead.x; dHead.y = -dHead.y; dHead.z = -dHead.z; dHead.w = -dHead.w; }
      const float sinHalf = AhegaoExpression::Dot({dHead.x, dHead.y, dHead.z}, jawOpenAxis);
      const float signedDeg = 2.f * std::atan2(sinHalf, dHead.w) * AhegaoExpression::RadiansToDegrees;
      if (std::isfinite(signedDeg) && std::abs(signedDeg) > 0.35f && std::abs(signedDeg) < 35.f) {
       jawDeg = std::clamp(signedDeg, -2.5f, 6.0f);
       jawMin = std::min(jawMin, jawDeg); jawMax = std::max(jawMax, jawDeg);
      }
     }
    }
    break;
   }
   default:
    break;
   }
  }

  if (lidDropCnt > 0) {
   const float v = std::clamp((lidDropSum / lidDropCnt) / closeDenomMm, 0.f, 1.f);
   trEyeClose[idx] = v > 0.03f ? v : 0.f;
   peakClose = std::max(peakClose, trEyeClose[idx]);
  }
  if (lowLidCnt > 0) {
   const float v = std::clamp((lowLidUpSum / lowLidCnt) / 3.5f, 0.f, 1.f);
   trEyeSmile[idx] = v > 0.03f ? v : 0.f;
  }
  if (eyeGazeCnt > 0) {
   const float avgPitch = eyePitchSum / eyeGazeCnt;
   const float avgInward = eyeInwardSum / eyeGazeCnt;
   if (avgPitch > 0.6f) trGazeUp[idx] = std::clamp(avgPitch / AhegaoExpression::EyeRollUpDegrees, 0.f, 1.0f);
   else if (avgPitch < -0.6f) trGazeDown[idx] = std::clamp(-avgPitch / AhegaoExpression::EyeDazedDownDegrees, 0.f, 1.0f);
   if (avgInward > 0.6f) trGazeCross[idx] = std::clamp(avgInward / AhegaoExpression::EyeCrossInwardDegrees, 0.f, 1.0f);
  }
  if (browMidCnt > 0) {
   const float midMm = browMidUp / browMidCnt;
   if (midMm > 0.25f) trBrowUp[idx] = std::clamp(midMm / 5.0f, 0.f, 1.f);
   else if (midMm < -0.25f) trBrowDown[idx] = std::clamp(-midMm / 5.0f, 0.f, 1.f);
  }
  if (browInCnt > 0 && browOutCnt > 0) {
   const float tilt = (browInUp / browInCnt) - (browOutUp / browOutCnt);
   if (tilt > 0.5f) trBrowSad[idx] = std::clamp(tilt / 8.0f, 0.f, 1.f);
   else if (tilt < -0.5f) trBrowAngry[idx] = std::clamp(-tilt / 6.0f, 0.f, 1.f);
  }
  if (mUpCnt > 0) trMouthUp[idx] = std::clamp(mUpSum / mUpCnt, -6.f, 8.f);
  float mDnClamped = 0.f;
  if (mDnCnt > 0) {
   mDnClamped = std::clamp(mDnSum / mDnCnt, -12.f, 6.f);
   trMouthDn[idx] = mDnClamped;
   if (std::abs(mDnClamped) > std::abs(peakMDn)) peakMDn = mDnClamped;
  }
  if (cCnt > 0) {
   trCornerUp[idx] = std::clamp(cUpSum / cCnt, -8.f, 8.f);
   trCornerWide[idx] = std::clamp(cWideSum / cCnt, -8.f, 8.f);
   if (std::abs(trCornerUp[idx]) > std::abs(peakCUp)) peakCUp = trCornerUp[idx];
  }
  if (mFwdCnt > 0) trMouthFwd[idx] = std::clamp(mFwdSum / mFwdCnt, -5.f, 5.f);
  if (teethCnt > 0) {
   // Keep lower teeth strictly bounded behind/above the lower lip contour so they never poke through the chin on non-SMC rigs.
   const float rawTeeth = teethSum / teethCnt;
   const float minSafeTeeth = std::max(-6.5f, std::min(0.f, mDnClamped) * 0.80f - 0.5f);
   trTeethUp[idx] = std::clamp(rawTeeth, minSafeTeeth, 1.5f);
   if (std::abs(trTeethUp[idx]) > std::abs(peakTeeth)) peakTeeth = trTeethUp[idx];
  }
  trJawDeg[idx] = jawDeg;
  if (std::abs(jawDeg) > std::abs(peakJaw)) peakJaw = jawDeg;
 }

 // Immediately restore ALL saved transforms so the game body/face never visibly twitches!
 restoreAllSaved();

 const float lidRange = lidMax - lidMin;
 const float browRange = browMax - browMin;
 const float mouthRange = mouthMax - mouthMin;
 const float gazeRange = gazeMax - gazeMin;
 const float jawRange = jawMax - jawMin;
 const bool hasFaceMotion = (lidRange > 0.7f || browRange > 0.7f || mouthRange > 0.7f || gazeRange > 2.5f || jawRange > 1.0f);
 if (!hasFaceMotion) {
  clip.loadFailed = true;
  return false;
 }

 clip.boneTracks.clear();
 for (auto& fb : faceBones) {
  if (!fb.hasBase || !fb.isFacialTrack) continue;
  fb.track.hasPos = fb.maxPosDev > 0.00008f;
  fb.track.hasRot = fb.maxRotSin > 0.002f;
  fb.track.hasScale = fb.maxScaleDev > 0.01f;
  if (fb.track.hasPos || fb.track.hasRot || fb.track.hasScale) {
   clip.boneTracks.push_back(std::move(fb.track));
  }
 }

 clip.curves.clear();
 auto pushTrack = [&](const char* name, std::vector<float>& vals, float minPeak) {
  float peak = 0.f;
  for (float v : vals) peak = std::max(peak, std::abs(v));
  if (peak > minPeak) clip.curves.push_back({name, std::move(vals)});
 };
 pushTrack("__clip_eye_close", trEyeClose, 0.04f);
 pushTrack("__clip_eye_smile", trEyeSmile, 0.04f);
 pushTrack("__clip_gaze_up", trGazeUp, 0.08f);
 pushTrack("__clip_gaze_down", trGazeDown, 0.08f);
 pushTrack("__clip_gaze_cross", trGazeCross, 0.08f);
 pushTrack("__clip_brow_up", trBrowUp, 0.04f);
 pushTrack("__clip_brow_down", trBrowDown, 0.04f);
 pushTrack("__clip_brow_angry", trBrowAngry, 0.04f);
 pushTrack("__clip_brow_sad", trBrowSad, 0.04f);
 pushTrack("__clip_mouth_upper_up_mm", trMouthUp, 0.25f);
 pushTrack("__clip_mouth_lower_up_mm", trMouthDn, 0.25f);
 pushTrack("__clip_mouth_corner_up_mm", trCornerUp, 0.25f);
 pushTrack("__clip_mouth_corner_wide_mm", trCornerWide, 0.25f);
 pushTrack("__clip_mouth_fwd_mm", trMouthFwd, 0.25f);
 pushTrack("__clip_mouth_teeth_up_mm", trTeethUp, 0.25f);
 pushTrack("__clip_mouth_jaw_deg", trJawDeg, 0.40f);

 if (clip.curves.empty() && clip.boneTracks.empty()) {
  clip.loadFailed = true;
  return false;
 }
 clip.duration = dur;
 clip.loaded = true;
 clip.displayName = NativeFacialAnim::FormatClipDisplayName(clip.name, clip.characterId, NativeFacialAnim::ClipKind::UnityClip, clip.duration);
 Log("NativeFacial sampled UnityClip: " + clip.name + " dur=" + std::to_string(dur) +
     " lidGap=" + std::to_string(lidGapMm) + "mm range=(lid=" + std::to_string(lidRange) +
     ",brow=" + std::to_string(browRange) + ",mouth=" + std::to_string(mouthRange) +
     ",gaze=" + std::to_string(gazeRange) + "deg) peak=(close=" + std::to_string(peakClose) +
     ",mDn=" + std::to_string(peakMDn) + ",cUp=" + std::to_string(peakCUp) +
     ",teeth=" + std::to_string(peakTeeth) + ",jaw=" + std::to_string(peakJaw) +
     "deg) curves=" + std::to_string(clip.curves.size()) +
     " boneTracks=" + std::to_string(clip.boneTracks.size()));
 return true;
}

bool NfLoadClipCurves(NativeFacialAnim::ClipEntry& clip) {
 if (clip.loaded) return !clip.curves.empty() || !clip.boneTracks.empty();
 if (clip.loadFailed) return false;
 if (clip.kind == NativeFacialAnim::ClipKind::UnityClip) {
  return NfSampleUnityClipFacial(clip);
 }
 if (!NfResolveContracts() || !ResolveSpawnContracts()) {
  clip.loadFailed = true;
  return false;
 }

 Pins local;
 void* loadedObj = nullptr;
 const int32_t motionType = (clip.kind == NativeFacialAnim::ClipKind::Pose) ? 1
  : (clip.kind == NativeFacialAnim::ClipKind::Emotion ? 2 : 3);

 // Strategy A: SkeletalMorphJsonAssetLoader.TryLoadManagedAnimation(assetPath, out anim)
 if (!loadedObj && clip.kind == NativeFacialAnim::ClipKind::Animation &&
     nativeFacial.mtdLoaderTryLoadManagedAnim && !clip.assetPath.empty() && runtime->string_new) {
  void* s = local.Keep(runtime->string_new(runtime->context, clip.assetPath.c_str()));
  if (s) {
   void* outAnim = nullptr;
   void* args[]{s, &outAnim};
   bool ok = false;
   void* boxed = NfInvoke(nativeFacial.mtdLoaderTryLoadManagedAnim, nullptr, args, &ok);
   const void* bPtr = (ok && boxed) ? runtime->object_unbox(runtime->context, boxed) : nullptr;
   if (bPtr && *static_cast<const bool*>(bPtr) && outAnim) {
    loadedObj = local.Keep(NfUnwrapAsyncHandle(outAnim));
   }
  }
 }

 // Strategy A2: SkeletalMorphJsonAssetLoader.TryLoadManaged(assetPathHash, motionType, out asset)
 auto tryManagedByHash = [&](int64_t hashVal) {
  if (loadedObj || hashVal == 0 || !nativeFacial.mtdLoaderTryLoadManaged) return;
  int64_t h = hashVal;
  int32_t mt = motionType;
  void* outAsset = nullptr;
  void* args[]{&h, &mt, &outAsset};
  bool ok = false;
  void* boxed = NfInvoke(nativeFacial.mtdLoaderTryLoadManaged, nullptr, args, &ok);
  const void* bPtr = (ok && boxed) ? runtime->object_unbox(runtime->context, boxed) : nullptr;
  if (bPtr && *static_cast<const bool*>(bPtr) && outAsset) {
   loadedObj = local.Keep(NfUnwrapAsyncHandle(outAsset));
  }
 };
 if (clip.pathHash != 0) tryManagedByHash(clip.pathHash);

 // Strategy B: SkeletalMorphJsonAssetLoader.LoadAnimation / LoadEmotion / LoadPose (unwrapping ISkeletalMorphJsonAsyncHandle!)
 auto tryLoaderByHash = [&](int64_t hashVal) {
  if (loadedObj || hashVal == 0) return;
  void* mtd = (clip.kind == NativeFacialAnim::ClipKind::Animation) ? nativeFacial.mtdLoaderLoadAnim
   : (clip.kind == NativeFacialAnim::ClipKind::Emotion ? nativeFacial.mtdLoaderLoadEmotion : nativeFacial.mtdLoaderLoadPose);
  if (!mtd) return;
  int64_t h = hashVal;
  void* lArgs[]{&h};
  bool ok = false;
  void* res = local.Keep(NfInvoke(mtd, nullptr, lArgs, &ok));
  if (ok && res) {
   void* unwrapped = NfUnwrapAsyncHandle(res);
   if (unwrapped) loadedObj = local.Keep(unwrapped);
  }
 };

 auto tryLoaderByPath = [&](const std::string& pathStr) {
  if (loadedObj || pathStr.empty() || !runtime->string_new) return;
  void* s = local.Keep(runtime->string_new(runtime->context, pathStr.c_str()));
  if (!s) return;
  void* hashArgs[]{s};
  void* boxedHash = local.Keep(SpawnInvoke(spawnContracts.hash, nullptr, hashArgs));
  void* hashPtr = boxedHash ? runtime->object_unbox(runtime->context, boxedHash) : nullptr;
  if (!hashPtr) return;
  const int64_t h = *static_cast<const int64_t*>(hashPtr);
  tryManagedByHash(h);
  tryLoaderByHash(h);
 };
 tryLoaderByHash(clip.pathHash);
 tryLoaderByPath(clip.assetPath);
 tryLoaderByPath(clip.jsonPath);
 if (!loadedObj && !clip.assetPath.empty()) tryLoaderByPath(NativeFacialAnim::ToLowerAscii(clip.assetPath));
 if (!loadedObj && !clip.jsonPath.empty()) tryLoaderByPath(NativeFacialAnim::ToLowerAscii(clip.jsonPath));

 // Strategy D: Unity ScriptableObject fallback via I18NAssetLoader.Load(hash, type, category)
 if (!loadedObj && !clip.assetPath.empty() && runtime->string_new) {
  void* soCls = (clip.kind == NativeFacialAnim::ClipKind::Animation) ? nativeFacial.clsAnimSO
   : (clip.kind == NativeFacialAnim::ClipKind::Emotion ? nativeFacial.clsEmotionSO : nativeFacial.clsPoseSO);
  void* ilType = soCls ? nativeFacialIl2Cpp.class_get_type(soCls) : nullptr;
  void* sysType = ilType ? nativeFacialIl2Cpp.type_get_object(ilType) : nullptr;
  if (sysType) {
   void* s = local.Keep(runtime->string_new(runtime->context, clip.assetPath.c_str()));
   void* hashArgs[]{s};
   void* boxedHash = s ? local.Keep(SpawnInvoke(spawnContracts.hash, nullptr, hashArgs)) : nullptr;
   void* hashPtr = boxedHash ? runtime->object_unbox(runtime->context, boxedHash) : nullptr;
   if (hashPtr) {
    uint8_t cat = 0;
    void* loadArgs[]{hashPtr, sysType, &cat};
    void* boxedHandle = local.Keep(SpawnInvoke(spawnContracts.load, nullptr, loadArgs));
    void* handle = boxedHandle ? runtime->object_unbox(runtime->context, boxedHandle) : nullptr;
    void* asset = handle ? local.Keep(SpawnInvoke(spawnContracts.get, handle)) : nullptr;
    if (asset && Living(asset)) loadedObj = asset;
   }
  }
 }

 if (!loadedObj) {
  clip.loadFailed = true;
  Log("NativeFacial load failed: " + clip.name + " asset=" + clip.assetPath + " json=" + clip.jsonPath);
  return false;
 }

 bool extracted = false;
 if (clip.kind == NativeFacialAnim::ClipKind::Animation) {
  extracted = NfExtractFromAnimObject(loadedObj, clip.duration, clip.curves);
 } else {
  extracted = NfExtractFromPoseObject(loadedObj, clip.curves);
  // If an Emotion object also contains a blink/speye animation or didn't have direct values, try anim extractor too.
  if (!extracted) extracted = NfExtractFromAnimObject(loadedObj, clip.duration, clip.curves);
 }

 if (!extracted) {
  clip.loadFailed = true;
  Log("NativeFacial extract empty: " + clip.name);
  return false;
 }

 clip.loaded = true;
 clip.displayName = NativeFacialAnim::FormatClipDisplayName(clip.name, clip.characterId, clip.kind, clip.duration);

 std::string ctrlSummary;
 for (size_t i = 0; i < std::min<size_t>(clip.curves.size(), 12); ++i) {
  if (i) ctrlSummary += ",";
  ctrlSummary += clip.curves[i].ctrlName;
 }
 Log("NativeFacial loaded: " + clip.displayName + " curves=" + std::to_string(clip.curves.size()) +
     " dur=" + std::to_string(clip.duration) + " ctrls=[" + ctrlSummary + "]");
 return true;
}

// ---- Compute per-morph bone-delta hints from the currently bound SMC character ----

void NfRefreshSmcBoneHints() {
 if (!ahegao.smc.ready || !ahegao.smc.core || !ahegao.frame.valid) {
  nativeFacial.cachedBoneHints.clear();
  nativeFacial.cachedHintSmcCore = nullptr;
  nativeFacial.cachedHintIdentity.clear();
  return;
 }
 if (nativeFacial.cachedHintSmcCore == ahegao.smc.core && nativeFacial.cachedHintIdentity == ahegao.identity) {
  return;
 }
 nativeFacial.cachedBoneHints.clear();
 nativeFacial.cachedHintSmcCore = ahegao.smc.core;
 nativeFacial.cachedHintIdentity = ahegao.identity;

 const auto& smc = ahegao.smc;
 const auto& frame = ahegao.frame;
 const size_t nBones = smc.bones.size();

 // Precompute each SMC bone's parent-to-head rotation for exact head-space projection.
 std::vector<PoseMath::Quaternion> boneParentToHead(nBones);
 std::vector<bool> boneHasFrame(nBones, false);
 for (size_t i = 0; i < nBones; ++i) {
  PoseMath::Vector3 posInHead{};
  PoseMath::Quaternion parentFromHead{};
  if (Living(smc.bones[i].state.bone) && ResolveBoneHeadSpace(smc.bones[i].state.bone, ahegao.head, posInHead, parentFromHead)) {
   boneParentToHead[i] = PoseMath::Inverse(parentFromHead);
   PoseMath::Normalize(boneParentToHead[i]);
   boneHasFrame[i] = true;
  }
 }

 for (const auto& [ctrlName, slice] : smc.namedSlices) {
  if (!slice.resolved || slice.count <= 0) continue;
  NativeFacialAnim::BoneDeltaHint hint{};
  float cornerUpSum = 0.f, cornerWideSum = 0.f;
  int cornerCnt = 0;
  float fwdSum = 0.f;
  int fwdCnt = 0;
  float lidDropSum = 0.f;
  int lidCnt = 0;
  float browUpSum = 0.f;
  int browCnt = 0;

  const int endIdx = std::min(slice.startIdx + slice.count, static_cast<int>(smc.entries.size()));
  for (int j = std::max(0, slice.startIdx); j < endIdx; ++j) {
   const auto& e = smc.entries[static_cast<size_t>(j)];
   if (e.boneId < 0 || e.boneId >= SmcCharacterBinding::kMaxBoneIds) continue;
   const int bIdx = smc.boneIdToIdx[static_cast<size_t>(e.boneId)];
   if (bIdx < 0 || static_cast<size_t>(bIdx) >= nBones || !boneHasFrame[static_cast<size_t>(bIdx)]) continue;

   const PoseMath::Vector3 dpLocal{e.dPosX, e.dPosY, e.dPosZ};
   if (!PoseMath::Finite(dpLocal)) continue;
   const PoseMath::Vector3 dpHead = PoseMath::Rotate(boneParentToHead[static_cast<size_t>(bIdx)], dpLocal);
   const float upMm = AhegaoExpression::Dot(dpHead, frame.up) * 1000.f;
   const float rightMm = AhegaoExpression::Dot(dpHead, frame.right) * 1000.f;
   const float fwdMm = AhegaoExpression::Dot(dpHead, frame.forward) * 1000.f;
   const auto& bn = smc.bones[static_cast<size_t>(bIdx)].nameLower;

   if (bn.find("lipmdn") != std::string::npos) {
    hint.lowerCenterUpMm += upMm;
    fwdSum += fwdMm; ++fwdCnt;
    hint.hasMouth = true;
   } else if (bn.find("lipmup") != std::string::npos) {
    hint.upperCenterUpMm += upMm;
    fwdSum += fwdMm; ++fwdCnt;
    hint.hasMouth = true;
   } else if (bn.find("lipldn1") != std::string::npos || bn.find("liplup1") != std::string::npos) {
    cornerUpSum += upMm;
    cornerWideSum += -rightMm; // Left corner outward = -right
    ++cornerCnt;
    hint.hasMouth = true;
   } else if (bn.find("liprdn1") != std::string::npos || bn.find("liprup1") != std::string::npos) {
    cornerUpSum += upMm;
    cornerWideSum += rightMm; // Right corner outward = +right
    ++cornerCnt;
    hint.hasMouth = true;
   } else if (bn.find("toothdn") != std::string::npos) {
    hint.teethUpMm += upMm;
    hint.hasMouth = true;
   } else if (bn == "jawjoint") {
    const float rotMag = std::abs(e.dRotX) + std::abs(e.dRotY) + std::abs(e.dRotZ);
    if (rotMag > 0.05f && rotMag < 45.f) {
     hint.jawDeg += std::clamp((upMm < 0.f ? 1.f : -1.f) * rotMag * 0.5f, -16.f, 16.f);
     hint.hasMouth = true;
    }
   } else if (bn.find("eyelf03joint") != std::string::npos || bn.find("eyert03joint") != std::string::npos) {
    lidDropSum += -upMm;
    ++lidCnt;
    hint.hasEyes = true;
   } else if (bn.find("browlf03joint") != std::string::npos || bn.find("browrt03joint") != std::string::npos) {
    browUpSum += upMm;
    ++browCnt;
    hint.hasBrows = true;
   }
  }

  if (cornerCnt > 0) {
   hint.cornerUpMm = cornerUpSum / static_cast<float>(cornerCnt);
   hint.cornerWideMm = cornerWideSum / static_cast<float>(cornerCnt);
  }
  if (fwdCnt > 0) hint.lipsFwdMm = fwdSum / static_cast<float>(fwdCnt);
  if (lidCnt > 0) hint.upperLidDropMm = lidDropSum / static_cast<float>(lidCnt);
  if (browCnt > 0) hint.browRaiseMm = browUpSum / static_cast<float>(browCnt);

  if (hint.hasMouth || hint.hasEyes || hint.hasBrows) {
   nativeFacial.cachedBoneHints[ctrlName] = hint;
   nativeFacial.cachedBoneHints[NativeFacialAnim::ToLowerAscii(ctrlName)] = hint;
  }
 }
}

// ---- Full Scan Coordinator ----

void RebuildNativeFacialCharacterOrder() {
 std::set<std::string> present;
 for (const auto& c : nativeFacial.clips) present.insert(c.characterId);

 nativeFacial.characterOrder.clear();
 const bool hasShared = present.contains("__shared__");
 if (hasShared) {
  nativeFacial.characterOrder.push_back("__shared__");
  present.erase("__shared__");
 }
 for (const auto& [charKey, label] : CharacterNames::All()) {
  (void)label;
  if (present.contains(charKey)) {
   nativeFacial.characterOrder.push_back(charKey);
   present.erase(charKey);
  }
 }
 for (const auto& extra : present) nativeFacial.characterOrder.push_back(extra);

 // Under __shared__ put Emotion first; under specific characters put UnityClip (idle/react) & Animation first!
 auto kindRank = [](const std::string& cid, NativeFacialAnim::ClipKind k) {
  if (cid == "__shared__") {
   if (k == NativeFacialAnim::ClipKind::Emotion) return 0;
   if (k == NativeFacialAnim::ClipKind::Animation) return 1;
   if (k == NativeFacialAnim::ClipKind::UnityClip) return 2;
   return 3;
  }
  if (k == NativeFacialAnim::ClipKind::UnityClip) return 0;
  if (k == NativeFacialAnim::ClipKind::Animation) return 1;
  if (k == NativeFacialAnim::ClipKind::Emotion) return 2;
  return 3;
 };
 std::stable_sort(nativeFacial.clips.begin(), nativeFacial.clips.end(), [&](const auto& a, const auto& b) {
  if (a.characterId != b.characterId) return a.characterId < b.characterId;
  const int ra = kindRank(a.characterId, a.kind), rb = kindRank(b.characterId, b.kind);
  if (ra != rb) return ra < rb;
  return a.displayName < b.displayName;
 });
 nativeFacial.clipIndexById.clear();
 for (size_t i = 0; i < nativeFacial.clips.size(); ++i) {
  nativeFacial.clipIndexById[nativeFacial.clips[i].id] = i;
 }

 // Keep valid selection or default to current active character if available.
 if (std::find(nativeFacial.characterOrder.begin(), nativeFacial.characterOrder.end(), nativeFacial.selectedCharacter) == nativeFacial.characterOrder.end()) {
  const std::string curRole = CurrentExpressionRoleId();
  if (!curRole.empty() && std::find(nativeFacial.characterOrder.begin(), nativeFacial.characterOrder.end(), curRole) != nativeFacial.characterOrder.end()) {
   nativeFacial.selectedCharacter = curRole;
  } else if (!nativeFacial.characterOrder.empty()) {
   nativeFacial.selectedCharacter = nativeFacial.characterOrder.front();
  } else {
   nativeFacial.selectedCharacter.clear();
  }
 }

 const auto* curClip = nativeFacial.SelectedClip();
 if (!curClip || curClip->characterId != nativeFacial.selectedCharacter) {
  nativeFacial.selectedClipId.clear();
  for (const auto& c : nativeFacial.clips) {
   if (c.characterId == nativeFacial.selectedCharacter) {
    nativeFacial.selectedClipId = c.id;
    break;
   }
  }
 }
}

std::filesystem::path NfCacheFilePath() {
 const auto studioPath = DefaultExpressionStudioPath();
 if (studioPath.empty()) return {};
 return studioPath.parent_path() / "native_facial_cache.json";
}

void NfSaveLocalCache() {
 const auto path = NfCacheFilePath();
 if (path.empty() || nativeFacial.clips.empty()) return;
 try {
  Presets::Json root = Presets::Json::object();
  root["version"] = 3;
  auto arr = Presets::Json::array();
  for (const auto& c : nativeFacial.clips) {
   if (c.kind == NativeFacialAnim::ClipKind::UnityClip) continue;
   arr.push_back({
    {"id", c.id},
    {"name", c.name},
    {"asset_path", c.assetPath},
    {"json_path", c.jsonPath},
    {"path_hash", c.pathHash},
    {"kind", static_cast<int>(c.kind)},
    {"character_id", c.characterId},
    {"duration", c.duration}
   });
  }
  root["clips"] = std::move(arr);
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  if (ofs) {
   ofs << root.dump(1);
   Log("NativeFacial cache saved: " + EfmiBridge::Utf8(path) + " (" + std::to_string(nativeFacial.clips.size()) + " clips)");
  }
 } catch (...) {
 }
}

bool NfLoadLocalCache() {
 nativeFacial.cacheTried = true;
 const auto path = NfCacheFilePath();
 if (path.empty()) return false;
 std::error_code ec;
 if (!std::filesystem::exists(path, ec)) return false;
 try {
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs) return false;
  Presets::Json root = Presets::Json::parse(ifs);
  if (!root.is_object() || root.value("version", 0) < 3 || !root.contains("clips") || !root["clips"].is_array()) return false;
  nativeFacial.clips.clear();
  nativeFacial.clipIndexById.clear();
  nativeFacial.characterOrder.clear();
  for (const auto& item : root["clips"]) {
   if (!item.is_object()) continue;
   const std::string name = item.value("name", std::string{});
   const std::string assetPath = item.value("asset_path", std::string{});
   const std::string jsonPath = item.value("json_path", std::string{});
   const int64_t pathHash = item.value("path_hash", int64_t{0});
   const int kindInt = item.value("kind", 0);
   const std::string charId = item.value("character_id", std::string{});
   const auto kind = (kindInt == 1) ? NativeFacialAnim::ClipKind::Emotion
    : (kindInt == 2 ? NativeFacialAnim::ClipKind::Pose : NativeFacialAnim::ClipKind::Animation);
   auto* e = NfRegisterCandidate(name, assetPath, jsonPath, pathHash, kind, charId);
   if (e) {
    e->duration = item.value("duration", 0.f);
    e->displayName = NativeFacialAnim::FormatClipDisplayName(e->name, e->characterId, e->kind, e->duration);
   }
  }
  if (nativeFacial.clips.empty()) return false;
  RebuildNativeFacialCharacterOrder();
  nativeFacial.status = "已由快取載入 " + std::to_string(nativeFacial.characterOrder.size()) + " 組角色共 " +
   std::to_string(nativeFacial.clips.size()) + " 個表情動畫";
  Log("NativeFacial cache loaded: groups=" + std::to_string(nativeFacial.characterOrder.size()) +
      " clips=" + std::to_string(nativeFacial.clips.size()));
  return true;
 } catch (...) {
  return false;
 }
}

void NfFinalizeScan() {
 const int manifestClips = static_cast<int>(nativeFacial.clips.size());
 int loadedHits = 0, probeHits = 0;
 NfScanLoadedObjects(loadedHits);
 // Only run the full 1800-path VFS fallback probe if manifest + loaded found nothing.
 if (nativeFacial.clips.empty()) {
  NfProbeStandardJsonPaths(probeHits);
 }

 RebuildNativeFacialCharacterOrder();

 if (nativeFacial.clips.empty()) {
  nativeFacial.status = "尚未掃描到原生表情動畫（請先進入可操作的遊戲場景後重試）";
 } else {
  NfSaveLocalCache();
  nativeFacial.status = "已掃描 " + std::to_string(nativeFacial.characterOrder.size()) + " 組角色共 " +
   std::to_string(nativeFacial.clips.size()) + " 個表情動畫";
  if (!nativeFacial.selectedClipId.empty()) {
   nativeFacial.loadPending = true;
  }
 }

 std::string perCharSummary;
 for (const auto& cid : nativeFacial.characterOrder) {
  int cnt = 0;
  for (const auto& c : nativeFacial.clips) if (c.characterId == cid) ++cnt;
  if (!perCharSummary.empty()) perCharSummary += ", ";
  perCharSummary += cid + "=" + std::to_string(cnt);
 }
 Log("NativeFacial scan complete: groups=" + std::to_string(nativeFacial.characterOrder.size()) +
     " clips=" + std::to_string(nativeFacial.clips.size()) +
     " (manifest=" + std::to_string(manifestClips) +
     " loaded=" + std::to_string(loadedHits) +
     " probe=" + std::to_string(probeHits) + ") [" + perCharSummary + "]");
}

void NfFilterMissingTagClips(int& outRemoved) {
 outRemoved = 0;
 if (!nativeFacial.mtdRmCheckExistsJson || nativeFacial.clips.empty()) return;

 const std::string probeA = "SkeletalMorph/SkeletalMorphAnim/Emotion/data_facialmorph_emotion_normal01";
 const std::string probeB = "SkeletalMorph/SkeletalMorphAnim/MorphAnimation/data_facialmorph_anim_pelica_anim_battle_blown_start";
 auto checkMode = [&](int mode, const std::string& rawJsonPath) -> bool {
  if (rawJsonPath.empty()) return false;
  std::string tail = rawJsonPath;
  if (tail.size() > 10 && NativeFacialAnim::ToLowerAscii(tail.substr(0, 10)) == "data/json/") tail = tail.substr(10);
  if (tail.size() > 5 && NativeFacialAnim::ToLowerAscii(tail.substr(tail.size() - 5)) == ".json") tail.resize(tail.size() - 5);
  std::string q;
  if (mode == 1) q = "Data/Json/" + tail + ".json";
  else if (mode == 2) q = tail + ".json";
  else if (mode == 3) q = tail;
  else if (mode == 4) q = "Data/Json/" + tail;
  else if (mode == 5) q = NativeFacialAnim::ToLowerAscii("Data/Json/" + tail + ".json");
  else if (mode == 6) q = NativeFacialAnim::ToLowerAscii(tail + ".json");
  else return false;
  return NfCheckJsonExists(q);
 };

 int activeMode = 0;
 for (int m = 1; m <= 6; ++m) {
  if (checkMode(m, probeA) || checkMode(m, probeB)) {
   activeMode = m;
   break;
  }
 }
 Log("NativeFacial filter CheckExistsJson mode=" + std::to_string(activeMode));
 if (activeMode == 0) return;

 std::vector<NativeFacialAnim::ClipEntry> kept;
 kept.reserve(nativeFacial.clips.size());
 for (auto& c : nativeFacial.clips) {
  if (c.loaded || c.jsonPath.empty() || checkMode(activeMode, c.jsonPath)) {
   kept.push_back(std::move(c));
  } else {
   ++outRemoved;
  }
 }
 if (!kept.empty()) {
  nativeFacial.clips = std::move(kept);
  nativeFacial.clipIndexById.clear();
  for (size_t i = 0; i < nativeFacial.clips.size(); ++i) {
   nativeFacial.clipIndexById[nativeFacial.clips[i].id] = i;
  }
 } else {
  outRemoved = 0;
 }
}

void RunNativeFacialScan() {
 nativeFacial.scanPending = false;
 nativeFacial.autoScanned = true;
 NfReleaseManifestScan();
 if (!hook || !runtime) {
  nativeFacial.status = "請先連接遊戲入口再掃描角色表情動畫";
  return;
 }
 if (!NfResolveContracts()) {
  nativeFacial.status = "遊戲原生表情動畫接口尚未就緒";
  return;
 }

 nativeFacial.clips.clear();
 nativeFacial.clipIndexById.clear();
 nativeFacial.characterOrder.clear();
 nativeFacial.validatedCharacters.clear();
 nativeFacial.clipPins.reset();
 nativeFacial.clipObjById.clear();
 nativeFacial.playing = false;
 nativeFacial.time = 0.f;

 int tagHits = 0, filteredOut = 0, behHits = 0, loadedHits = 0, animClipHits = 0, probeHits = 0;
 NfScanGameplayTagRegistry(tagHits);
 NfFilterMissingTagClips(filteredOut);
 NfScanCharacterEmotionBehaviours(behHits);
 NfScanLoadedObjects(loadedHits);
 NfScanAnimatorClips(animClipHits);
 if (nativeFacial.clips.empty()) {
  NfProbeStandardJsonPaths(probeHits);
 }

 RebuildNativeFacialCharacterOrder();

 if (nativeFacial.clips.empty()) {
  nativeFacial.status = "尚未掃描到原生表情動畫（請先進入可操作的遊戲場景後重試）";
 } else {
  NfSaveLocalCache();
  nativeFacial.status = "已掃描 " + std::to_string(nativeFacial.characterOrder.size()) + " 組角色共 " +
   std::to_string(nativeFacial.clips.size()) + " 個表情（含 " + std::to_string(animClipHits) + " 個角色動作）";
  if (!nativeFacial.selectedClipId.empty()) {
   nativeFacial.loadPending = true;
  }
 }

 std::string perCharSummary;
 for (const auto& cid : nativeFacial.characterOrder) {
  int cnt = 0;
  for (const auto& c : nativeFacial.clips) if (c.characterId == cid) ++cnt;
  if (!perCharSummary.empty()) perCharSummary += ", ";
  perCharSummary += cid + "=" + std::to_string(cnt);
 }
 Log("NativeFacial scan complete: groups=" + std::to_string(nativeFacial.characterOrder.size()) +
     " clips=" + std::to_string(nativeFacial.clips.size()) +
     " (tags=" + std::to_string(tagHits) +
     " filtered=" + std::to_string(filteredOut) +
     " beh=" + std::to_string(behHits) +
     " loaded=" + std::to_string(loadedHits) +
     " animClips=" + std::to_string(animClipHits) +
     " probe=" + std::to_string(probeHits) + ") [" + perCharSummary + "]");
}

void ReflectNativeFacialToStudio() {
 auto* clip = nativeFacial.SelectedClip();
 if (!clip) return;
 if (!clip->loaded && !NfLoadClipCurves(*clip)) {
  nativeFacial.status = "載入失敗（遊戲中無對應檔案）：" + clip->displayName;
  return;
 }
 NfRefreshSmcBoneHints();
 const int slotIdx = std::clamp(ahegao.studio.activeSlot, 0, AhegaoExpression::StudioSlotCount - 1);
 auto& targetSlot = ahegao.studio.slots[static_cast<size_t>(slotIdx)];
 const auto eval = NativeFacialAnim::EvaluateClipToStudioSlot(
  *clip, nativeFacial.time, targetSlot,
  nativeFacial.cachedBoneHints.empty() ? nullptr : &nativeFacial.cachedBoneHints);
 targetSlot = eval.slot;
 ahegao.studio.previewEnabled = true;
 if (clip->kind == NativeFacialAnim::ClipKind::UnityClip && !clip->boneTracks.empty()) {
  if (ahegao.directClipId != clip->id || ahegao.directBoneTracks.size() != clip->boneTracks.size()) {
   ahegao.directClipId = clip->id;
   ahegao.directBoneTracks = clip->boneTracks;
  }
  ahegao.directDuration = clip->duration;
  ahegao.directTime = nativeFacial.time;
  ahegao.directBoneActive = true;
 } else {
  ahegao.directBoneActive = false;
 }
 SyncExpressionIdleStatus();
 const bool isAnimatedKind = (clip->kind == NativeFacialAnim::ClipKind::Animation || clip->kind == NativeFacialAnim::ClipKind::UnityClip);
 const bool isStatic = !isAnimatedKind || (clip->duration <= 0.01f);
 if (ahegao.directBoneActive) {
  nativeFacial.status = "原汁骨架重播（" + std::to_string(clip->boneTracks.size()) + " 臉部骨架）· 同步槽位 " +
   std::string(AhegaoExpression::StudioSlotLabelUtf8(slotIdx));
 } else {
  nativeFacial.status = std::string(isStatic ? "靜態表情已套用至槽位 " : "已反映至工作台槽位 ") +
   std::string(AhegaoExpression::StudioSlotLabelUtf8(slotIdx)) +
   " · 控制 " + std::to_string(eval.mappedControls) + "/" + std::to_string(clip->curves.size()) +
   (isStatic ? "（靜態姿勢無時間軸）" : "");
 }
}

void NfValidateCharacterClips(const std::string& charId) {
 if (charId.empty() || nativeFacial.validatedCharacters.contains(charId)) return;
 if (!hook || !runtime || !NfResolveContracts()) return;
 nativeFacial.validatedCharacters.insert(charId);

 int keptCount = 0, removedCount = 0;
 std::vector<NativeFacialAnim::ClipEntry> kept;
 kept.reserve(nativeFacial.clips.size());
 for (auto& c : nativeFacial.clips) {
  if (c.characterId != charId) {
   kept.push_back(std::move(c));
   continue;
  }
  if (!c.loaded && !c.loadFailed) {
   NfLoadClipCurves(c);
  }
  if (c.loaded && (!c.curves.empty() || !c.boneTracks.empty())) {
   kept.push_back(std::move(c));
   ++keptCount;
  } else {
   ++removedCount;
  }
 }
 if (removedCount > 0 || keptCount > 0) {
  nativeFacial.clips = std::move(kept);
  RebuildNativeFacialCharacterOrder();
  NfSaveLocalCache();
  Log("NativeFacial validated " + charId + ": valid=" + std::to_string(keptCount) + " removed=" + std::to_string(removedCount));
 }
}

void PumpNativeFacialAnim(float dt) {
 if (!nativeFacial.cacheTried) {
  NfLoadLocalCache();
 }
 if (nativeFacial.scanPending) {
  RunNativeFacialScan();
 }
 if (nativeFacial.manifestScan.active) {
  if (NfStepManifestScan(5)) {
   NfFinalizeScan();
  }
  return;
 }
 if (nativeFacial.loadPending) {
  nativeFacial.loadPending = false;
  if (!nativeFacial.selectedCharacter.empty()) {
   NfValidateCharacterClips(nativeFacial.selectedCharacter);
  }
  if (auto* clip = nativeFacial.SelectedClip()) {
   if (!clip->loaded) NfLoadClipCurves(*clip);
   if (clip->loaded && nativeFacial.autoReflect) {
    nativeFacial.time = std::clamp(nativeFacial.time, 0.f, std::max(0.f, clip->duration));
    nativeFacial.dirty = true;
   }
  }
 }
 if (nativeFacial.playing) {
  if (auto* clip = nativeFacial.SelectedClip()) {
   if (!clip->loaded) NfLoadClipCurves(*clip);
   if (clip->loaded && clip->duration > 0.05f) {
    const float safeDt = (std::isfinite(dt) && dt > 0.f) ? std::min(dt, 0.1f) : (1.f / 60.f);
    nativeFacial.time += safeDt;
    if (nativeFacial.time > clip->duration) {
     nativeFacial.time = std::fmod(nativeFacial.time, clip->duration);
    }
    nativeFacial.dirty = true;
   } else {
    nativeFacial.playing = false;
    nativeFacial.dirty = true;
   }
  } else {
   nativeFacial.playing = false;
  }
 }
 if (nativeFacial.dirty) {
  nativeFacial.dirty = false;
  ReflectNativeFacialToStudio();
 }
}

Presets::Json NativeFacialJson() {
 auto chars = Presets::Json::array();
 for (const auto& cid : nativeFacial.characterOrder) {
  int cnt = 0;
  for (const auto& c : nativeFacial.clips) if (c.characterId == cid) ++cnt;
  chars.push_back({{"id", cid}, {"name", NativeFacialAnim::CharacterGroupLabel(cid)}, {"count", cnt}});
 }
 auto clipsArr = Presets::Json::array();
 for (const auto& c : nativeFacial.clips) {
  if (c.characterId != nativeFacial.selectedCharacter) continue;
  clipsArr.push_back({
   {"id", c.id},
   {"name", c.displayName},
   {"kind", static_cast<int>(c.kind)},
   {"duration", c.duration},
   {"loaded", c.loaded}
  });
 }
 const auto* cur = nativeFacial.SelectedClip();
 return {
  {"status", nativeFacial.status},
  {"selected_character", nativeFacial.selectedCharacter},
  {"selected_clip", nativeFacial.selectedClipId},
  {"selected_clip_name", cur ? cur->displayName : ""},
  {"playing", nativeFacial.playing},
  {"time", nativeFacial.time},
  {"duration", cur ? cur->duration : 0.f},
  {"curve_count", cur ? static_cast<int>(cur->curves.size()) : 0},
  {"characters", chars},
  {"clips", clipsArr}
 };
}
