#import <Foundation/Foundation.h>
#import <os/lock.h>
#import <sys/stat.h>
#import <fcntl.h>
#import <unistd.h>

class Vvector3 {
public:
    float x;
    float y;
    float z;
    Vvector3() : x(0), y(0), z(0) {}
    Vvector3(float x1, float y1, float z1) : x(x1), y(y1), z(z1) {}
    Vvector3(const Vvector3 &v);
    ~Vvector3();
};
Vvector3::Vvector3(const Vvector3 &v) : x(v.x), y(v.y), z(v.z) {}
Vvector3::~Vvector3() {}

struct PlayerID {
    uint32_t m_Value;   // 0x00
    uint32_t m_ID;      // 0x04
    uint8_t  m_TeamID;  // 0x08
    uint8_t  m_ShortID; // 0x09
    uint8_t  _pad[0x10 - 0x0A];
    uint64_t m_IDMask;  // 0x10
};

static inline void* RD(void* base, uintptr_t off) {
    return *(void**)((uintptr_t)base + off);
}
static inline bool RDbool(void* base, uintptr_t off) {
    return *(bool*)((uintptr_t)base + off);
}

typedef void message_CHDLJFJCPFN_o;
struct message_DEACEIFBHJK_o;
struct message_CHDLJFJCPFN_o2 {
    void *klass;
    void *monitor;
    bool UDPClientMessageBase_m_GetFromPool;
    uint32_t ALFINFGBOBE;
    uint16_t ECDBFHHNPMI;
    uint16_t EKCONDDBKFO;
    uint32_t BJBPPEBIPFA;
    uint32_t LIIGLCNGOHG;
    int32_t PIAMIOFEBKF;
    uint32_t HCMIEJEBKAL;
    uint8_t ODCJPCEJHPK;
    uint32_t CEDJCPLOLNE;
    message_DEACEIFBHJK_o* CNEICNJFGLM;
    message_DEACEIFBHJK_o* PGDEDHFOMCN;
    monoList<float*> * AALHLOAJLEE;
    uint32_t HOBOHHJNDNH;
    float AILHIPMKJKJ;
    uint64_t LHGGPCFJNOO;
    int8_t ACAKHEABPEJ;
    bool MJIHLDJNHLF;
    bool MBGCAHPACOH;
    monoList<int*> * FIKOAMIDEHL;
    float IOGIIEFAALP;
    bool HDEJLJKNLCI;
};

struct COW_GamePlay_IHAAMHPPLMG_o {
 uint32_t NBPDJAAAFBH;
 uint32_t JEDDPHIHGKL;
 uint8_t IOICFFEKAIL;
 uint8_t PHAFNFOFFDB;
 uint64_t BNFAIDHEHOM;
};

struct DamageInfo2_o{
    void *klass;
    void *monitor;
    int32_t DBLBLKADCNP;
    int32_t KENBMOOEHBG;
    monoString* JANPNJIFOJJ;
    bool NNNADMOFPIE;
    COW_GamePlay_IHAAMHPPLMG_o DHGCIEKPBFA;
    void* GPBDEDFKJNA;
    int32_t PIAMIOFEBKF;
    Vector3 CNEICNJFGLM;
    Vector3 HECJHKEDFEB;
    Vector3 JNLGFLFLBHO;
    uint8_t ACAKHEABPEJ;
    bool MJIHLDJNHLF;
    int32_t LOKIMAEAPCB;
    Dictionary<uint8_t*, void **> *FHLFLAHCIBN;
};

struct DamageInfo_o{

    void *klass;
    void *monitor;
    int32_t DBLBLKADCNP;
    int32_t KENBMOOEHBG;
    monoString* JANPNJIFOJJ;
    bool NNNADMOFPIE;
    COW_GamePlay_IHAAMHPPLMG_o DHGCIEKPBFA;
    void* GPBDEDFKJNA;
    int32_t PIAMIOFEBKF;
    Vector3 CNEICNJFGLM;
    Vector3 HECJHKEDFEB;
    Vector3 JNLGFLFLBHO;
    uint8_t ACAKHEABPEJ;
    bool MJIHLDJNHLF;
    int32_t LOKIMAEAPCB;
    Dictionary<uint8_t*, void **> *FHLFLAHCIBN;
};

namespace Save {
    extern void* DamageInfo;
    extern clock_t AimDelay;
    extern const clock_t AimFPS; // 15 FPS = 1 shot every ~66ms
    const clock_t AimFPS_V6 = CLOCKS_PER_SEC / 20;
}
namespace Save {
    extern void* DamageInfo;
    extern clock_t AimDelay;
    extern const clock_t AimFPS;
     clock_t AimDelayV6 = 0;
}
void* Save::DamageInfo = nullptr;

void DamageInfoHook(void* Player) {
    Save::DamageInfo = Player;
}

std::string monoStringToStdString(monoString* mStr) {
    if (mStr == nullptr) return "";
    return std::string(mStr->toCString());
}

void* get_main() {
    static void* (*func)() = (void *(*)())getRealOffset(Offsets::get_main);
    return func();
}

void* get_transform(void* obj) {
    static void* (*func)(void*) = (void *(*)(void *))getRealOffset(Offsets::get_transform);
    return func(obj);
}

void* get_transformNode(void* obj) {
    static void* (*func)(void*) = (void *(*)(void *))getRealOffset(Offsets::get_transformNode);
    return func(obj);
}

Vector3 WorldToViewpoint(void* cam, Vector3 pos, int eye) {
    static Vector3 (*func)(void*, Vector3, int) = (Vector3(*)(void *, Vector3, int))getRealOffset(Offsets::WorldToViewpoint);
    return func(cam, pos, eye);
}

Vector3 get_position(void* obj) {
    static Vector3 (*func)(void*) = (Vector3(*)(void *))getRealOffset(Offsets::get_position);
    return func(obj);
}

bool IsTeammate(void* player) {
    static bool (*func)(void*) = (bool (*)(void *))getRealOffset(Offsets::Team);
    return player ? func(player) : false;
}

static auto IsFalling(void *player) {
    auto (*_IsFalling)(void *player) = (bool (*)(void *))getRealOffset(Offsets::IsFalling);
    return _IsFalling(player);
}

bool get_IsDieing(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_IsDieing);
    return player ? func(player) : false;
}

bool get_IsVisible(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_IsVisible);
    return player ? func(player) : false;
}

void* GetLocalPlayer(void* game) {
    static void* (*func)(void*) = (void* (*)(void*))getRealOffset(Offsets::GetLocalPlayer);
    return func(game);
}

void* Curent_Match() {
    static void* (*func)(void*) = (void* (*)(void*))getRealOffset(Offsets::CurrentMatch);
    return func(nullptr);
}

void* Camera_main() {
    static void* (*func)(void*) = (void* (*)(void*))getRealOffset(Offsets::Camera_main);
    return func(nullptr);
}

Quaternion GetRotation(void* player) {
    static Quaternion (*func)(void*) = (Quaternion (*)(void*))getRealOffset(Offsets::GetRotation);
    return player ? func(player) : Quaternion();
}

bool get_isLocalTeam(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_isLocalTeam);
    return player ? func(player) : false;
}

bool get_IsSighting(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_IsSighting);
    return player ? func(player) : false;
}

bool get_IsFiring(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_IsFiring);
    return player ? func(player) : false;
}

bool get_IsWalking(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_IsWalking);
    return player ? func(player) : false;
}

bool get_IsCrouching(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_IsCrouching);
    return player ? func(player) : false;
}

bool get_InPhysicFreeze(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::get_InPhysicFreeze);
    return player ? func(player) : false;
}

bool IsInVehicle(void* player) {
    static bool (*func)(void*) = (bool (*)(void*))getRealOffset(Offsets::IsInVehicle);
    return player ? func(player) : false;
}

Vector3 WorldToScreenPoint(void* worldCam, Vector3 worldPos) {
    static Vector3 (*func)(void*, Vector3) = (Vector3 (*)(void*, Vector3))getRealOffset(Offsets::WorldToScreenPoint);
    return func(worldCam, worldPos);
}

void* GetHeadPositions(void* player) {
    static void* (*func)(void*) = (void* (*)(void*))getRealOffset(Offsets::GetHeadPositions);
    return player ? func(player) : nullptr;
}

void* Component_GetTransform(void* component) {
    static void* (*func)(void*) = (void *(*)(void*))getRealOffset(Offsets::Component_GetTransform);
    return component ? func(component) : nullptr;
}

Quaternion GetRotationToTheLocation(Vector3 Target, float Height, Vector3 MyEnemy) {
    return Quaternion::LookRotation((Target + Vector3(0, Height, 0)) - MyEnemy, Vector3(0, 1, 0));
}

monoString* get_Nickname(void* player) {
    static monoString* (*func)(void*) = (monoString* (*)(void*))getRealOffset(Offsets::Local);
    return player ? func(player) : nullptr;
}

Vector3 get_Position(void *player)
{
    return ((Vector3 (*)(void *))getRealOffset(Offsets::get_position))(player);
}

static void* Player_GetHeadCollider(void* player) {
    typedef void* (*tPlayer_GetHeadCollider)(void*);
    static tPlayer_GetHeadCollider fn = (tPlayer_GetHeadCollider)getRealOffset(Offsets::Player_GetHeadCollider);
    return fn ? fn(player) : nullptr;
}

static Vector3 Transform_GetPosition(void* player) {
    typedef void (*tTransform_GetPosition)(void*, Vector3*);
    static tTransform_GetPosition fn = (tTransform_GetPosition)getRealOffset(Offsets::Transform_GetPosition);

    Vector3 out = Vector3::Zero();
    if (fn && player)
        fn(player, &out);
    return out;
}

static void* GetTransform(void* player) {
    if (!player) return nullptr;

    typedef void* (*tGetTransform)(void*);
    static tGetTransform fn = (tGetTransform)getRealOffset(Offsets::Component_GetTransform);
    return fn ? fn(player) : nullptr;
}

static void* GetAnimator(void* player) {
    if (!player) return nullptr;

    typedef void* (*tGetAnimator)(void*);
    static tGetAnimator fn = (tGetAnimator)getRealOffset(Offsets::GetAnimator);
    return fn ? fn(player) : nullptr;
}

static bool Physics_Raycast(Vector3 camLocation, Vector3 headLocation, unsigned int LayerID, void* collider) {
    typedef bool (*tPhysics_Raycast)(Vector3, Vector3, unsigned int, void*);
    static tPhysics_Raycast fn = (tPhysics_Raycast)getRealOffset(Offsets::Physics_Raycast);
    return fn ? fn(camLocation, headLocation, LayerID, collider) : false;
}

bool IsVisible(void* player) {
    if (!player) return false;

    void* hitObj = nullptr;
    Vector3 cameraLocation = Transform_GetPosition(Component_GetTransform(Camera_main()));
    Vector3 headLocation = Transform_GetPosition(Component_GetTransform(Player_GetHeadCollider(player)));

    if (Physics_Raycast(cameraLocation, headLocation, 12, &hitObj)) {
        void* expectedCollider = Player_GetHeadCollider(player);
        return hitObj == expectedCollider;
    }

    return true;
}

bool IsClientBot(void* player) {
    return *(bool*)((uintptr_t)player + Offsets::IsClientBot);
}

bool IsAvatar(void* player) {
    return *(bool*)((uintptr_t)player + Offsets::IsAvatarInit);
}

Vector3 GetHipPosition(void* player) {
    void* HipITF = *(void**)((uintptr_t)player + Offsets::HipPosition);
    void* HipTF = get_transformNode(HipITF);
    return get_position(HipTF);
}

Vector3 GetLeftShoulderPosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::LeftShoulderPosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetRightShoulderPosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::RightShoulderPosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetLeftAnklePosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::LeftAnklePosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetRightAnklePosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::RightAnklePosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetLeftToePosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::LeftToePosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetRightToePosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::RightToePosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetLeftHandPosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::LeftHandPosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetRightHandPosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::RightHandPosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetRightForeArmPosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::RightForeArmPosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

Vector3 GetLeftForeArmPosition(void* player) {
    void* ITF = *(void**)((uintptr_t)player + Offsets::LeftForeArmPosition);
    void* TF = get_transformNode(ITF);
    return get_position(TF);
}

static Vector3 CameraMain(void* player) {
    void* tf = *(void**)((uintptr_t)player + Offsets::CameraMain);
    return get_position(tf);
}

Vector3 getPosition(void *transform) {
    return get_position(Component_GetTransform(transform));
}

static Vector3 GetForward(void* player) {
    static Vector3 (*func)(void*) = (Vector3 (*)(void*))getRealOffset(Offsets::GetForward);
    return player ? func(player) : Vector3();
}

std::string getPlayerNickname(void* player) {
    if (player == nullptr) return "";
    monoString* mStr = get_Nickname(player);
    return monoStringToStdString(mStr);
}


static Vector3 GetHeadPosition(void* player) {
    return get_position(GetHeadPositions(player));
}

Vector3 GetNeckPosition(void* player) {
    Vector3 head = GetHeadPosition(player);
    Vector3 foot = get_position(Component_GetTransform(player));

    if (foot == Vector3(0, 0, 0)) {
        foot = Vector3(head.x, head.y - 1.0f, head.z);
    }

    float proportion = 0.9f;
    return head + (foot - head) * proportion;
}

Vector3 GetChestPosition(void* player) {
    Vector3 head = GetHeadPosition(player);
    Vector3 foot = get_position(Component_GetTransform(player));

    if (foot == Vector3(0, 0, 0)) {
        foot = Vector3(head.x, head.y - 1.0f, head.z);
    }

    float proportion = 0.75f;
    return head + (foot - head) * proportion;
}

int get_HP(void* player) {
    static int (*func)(void*) = (int (*)(void*))getRealOffset(Offsets::get_HP);
    return func(player);
}

int get_maxHP(void* player) {
    static int (*func)(void*) = (int (*)(void*))getRealOffset(Offsets::get_maxHP);
    return func(player);
}

bool IsLocalPlayer(void* player) {
    static bool (*func)(void*) = (bool (*)(void *))getRealOffset(Offsets::Local);
    return player ? func(player) : false;
}

bool IsMatchRunning(void* match) {
    if (!match) return false;
    return *(int*)((uintptr_t)match + Offsets::Match_State) == 1;
}

static int32_t TakeDamage(void *_this, int32_t KOCMLPLOILD,PlayerID HLJDHPGGODB, void* JIIJIFKKCCB, int32_t BOEIBGAABDL, Vector3 NJMFBKNHMBP, Vector3 DOBOBMFMKBJ, monoList<float *> *NBKBEBFNDBE, void* damagerWeaponDynamicInfo, uint32_t damagerVehicleID) {
    return ((int32_t (*)(void*, int32_t, PlayerID, void*, int32_t, Vector3, Vector3, monoList<float *> *, void*, uint32_t))getRealOffset(Offsets::Player_TakeDamage))(_this, KOCMLPLOILD, HLJDHPGGODB, JIIJIFKKCCB, BOEIBGAABDL, NJMFBKNHMBP, DOBOBMFMKBJ, NBKBEBFNDBE, damagerWeaponDynamicInfo, damagerVehicleID);

}

void* GetHeadTF(void *player)
{
    return ((void* (*)(void *))getRealOffset(Offsets::GetHeadPositions))(player); //public virtual Transform GetHeadTF() { } // okk
}

void* GetHipTF(void *player)
{
    return ((void* (*)(void *))getRealOffset(Offsets::GetHipTF)) (player); //public virtual Transform GetHeadTF() { } // okk
}

void *get_gameObject(void *Pthis)
{
    return ((void* (*)(void *))getRealOffset(Offsets::get_gameObject))(Pthis);//public GameObject get_gameObject() { }->component // okkk
}

void *get_HeadCollider(void *pthis)
{
    return ((void* (*)(void *))getRealOffset(Offsets::get_HeadCollider))(pthis); // okk
}

void *GKHECDLGAJA(void *pthis, void* a1)
{
    return ((void* (*)(void *,void *))getRealOffset(Offsets::GetAimingAttackableEntity))(pthis,a1);
}

monoList<float *> *LCLHHHKFCFP(void *Weapon,void *CAGCICACKCF,void *HFBDJJDICLN,bool LDGHPOPPPNL,void* DamageInfo)
{
    return ((monoList<float *> * (*)(void*,void*,void*,bool,void*))getRealOffset(Offsets::GenerateCheckParams))(Weapon,CAGCICACKCF,HFBDJJDICLN,LDGHPOPPPNL,DamageInfo);// okk
}

static void StartFiring(void *Player, void *WeaponOnHand) {
    void (*_StartFiring)(void *, void *) = (void (*)(void *, void *))getRealOffset(Offsets::Player_StartFiring_Internal);//public override void StartFiring(Weapon weapon) { } // okk
    return _StartFiring(Player, WeaponOnHand);
}

int GetTypeWeapon(void *player)
{
    return ((int (*)(void *))getRealOffset(Offsets::Weapon_GetType))(player); //wrong
}

static void *GetWeaponOnHand1(void *local) {
    void *(*_GetWeaponOnHand1)(void *local) = (void *(*)(void *))getRealOffset(Offsets::GetWeaponOnHand);//public Weapon GetWeaponOnHand() { } //okk
    return _GetWeaponOnHand1(local);
}

static int GetWeapon(void* enemy) {
    int (*GetWeapon)(void *player) = (int(*)(void *))getRealOffset(Offsets::GetItemDataID);// public uint IDOGDPOPGAI() { },public uint GetItemDataID() { }-> class ItemBase

    return GetWeapon(enemy); 
}

static void SwapWeapon(void *player, int POFFNNMOOBM, bool GDKLMFLNNGM) {
    void (*_SwapWeapon)(void *player, int POFFNNMOOBM, bool GDKLMFLNNGM) = (void (*)(void *, int, bool))getRealOffset(Offsets::ChangeInventoryOnHand); // okk
    _SwapWeapon(player, POFFNNMOOBM, GDKLMFLNNGM);
}

void *Alloc()
{
    return ((void* (*)(void *))getRealOffset(Offsets::Alloc))(0);
}


void *AllocCopyFrom()
{
    return ((void* (*)(void *))getRealOffset(Offsets::AllocCopyFrom))(Alloc());
}

static void set_aim_manual(void* player, Quaternion look, bool needCount = true)
{
    if (!player)
        return;

    *(Quaternion*)((uintptr_t)player + Offsets::Player_AimQuaternion) = look;

    if (needCount)
    {
        (*(uint32_t*)((uintptr_t)player + Offsets::Player_AimCounter))++;
    }
}

static inline double NowSec() {
#ifdef __OBJC__
    return CACurrentMediaTime();
#else
    using namespace std::chrono;
    static const steady_clock::time_point t0 = steady_clock::now();
    return duration<double>(steady_clock::now() - t0).count();
#endif
}

static inline bool IsValidPlayerID(const PlayerID& id) {
    return (id.m_ID != 0u) || (id.m_Value != 0u) || (id.m_IDMask != 0ull);
}
static inline bool ReadPlayerID(void* base, uintptr_t off, PlayerID& out) {
    if (!base) return false;
    std::memcpy(&out, (void*)((uintptr_t)base + off), sizeof(PlayerID));
    return true;
}

static bool IsSpectating_ByIDs_Gated(void* match) {
    if (!match) return false;
    PlayerID localId{}, traceId{};
    if (!ReadPlayerID(match, Offsets::LocalPlayerID,  localId))  return false; 
    if (!ReadPlayerID(match, Offsets::TracePlayerID, traceId))  return false; 
    if (!IsValidPlayerID(localId) || !IsValidPlayerID(traceId)) return false;
    return std::memcmp(&localId, &traceId, sizeof(PlayerID)) != 0;
}

static bool IsSpectating_ByTargets_Gated(void* match) {
    if (!match) return false;
    void* owner = RD(match, Offsets::LocalPlayer);
    if (!owner) return false;

    auto dict = *(Dictionary<uint8_t*, void**>**)((uintptr_t)match + Offsets::MatchPlayers);
    if (!dict || dict->getNumValues() == 0) return false;

    void* observed = nullptr;
    for (int i = 0; i < dict->getNumValues(); ++i) {
        void* p = dict->getValues()[i];
        if (!p) continue;
        bool isObTarget = *(bool*)((uintptr_t)p + Offsets::IsObserverTarget); 
        if (isObTarget) { observed = p; break; }
    }
    if (!observed) return false;
    return observed != owner;
}

static bool HasObserverModules_Ready(void* match) {
    if (!match) return false;
    void* ob = RD(match, Offsets::LocalObserver); 
    void* sp = RD(match, Offsets::LocalSpectator); 
    const bool obReady = (ob && RDbool(ob, Offsets::ObserverIsInited)); 
    const bool spReady = (sp && RDbool(sp, Offsets::SpectatorIsInited)); 
    return obReady || spReady; 
}

static bool IsSpectating_ByCameraDetach_Gated(void* match) {
    if (!match) return false;

    void* owner = RD(match, Offsets::LocalPlayer);
    if (!owner) return false;

    if (!HasObserverModules_Ready(match)) return false;

    void* cam = Camera_main();
    if (!cam) return false;

    void* camTF   = Component_GetTransform(cam);
    void* ownerTF = Component_GetTransform(owner);
    if (!camTF || !ownerTF) return false;

    return (camTF != ownerTF);
}

static bool IsSpectating_ByTraceID_AliveAgnostic(void* match) {
    if (!match) return false;

    PlayerID localId{}, traceId{};
    if (!ReadPlayerID(match, Offsets::LocalPlayerID,  localId)) return false;   
    if (!ReadPlayerID(match, Offsets::TracePlayerID, traceId)) return false;  

    if (!IsValidPlayerID(localId) || !IsValidPlayerID(traceId))
        return false;

    if (!HasObserverModules_Ready(match))
        return false;

    return std::memcmp(&localId, &traceId, sizeof(PlayerID)) != 0;
}

static bool IsSpectating_ByObserverTargetFlag(void* match) {
    if (!match) return false;

    void* owner = RD(match, Offsets::LocalPlayer); 
    if (!owner) return false;

    auto dict = *(Dictionary<uint8_t*, void**>**)((uintptr_t)match + Offsets::MatchPlayers);
    if (!dict || dict->getNumValues() == 0) return false;

    void* observed = nullptr;
    for (int i = 0; i < dict->getNumValues(); ++i) {
        void* p = dict->getValues()[i];
        if (!p) continue;

        bool isObTarget = *(bool*)((uintptr_t)p + Offsets::IsObserverTarget);
        if (isObTarget) { observed = p; break; }
    }
    if (!observed) return false;

    return (observed != owner);
}

static bool CameraFirmlyOnOwnerAlive(void* match) {
    if (!match) return false;

    void* owner = RD(match, Offsets::LocalPlayer);
    if (!owner) return false;

    const bool alive = (get_HP(owner) > 0) && !get_IsDieing(owner) && !RDbool(owner, Offsets::IsPendingRevive);
    if (!alive) return false;

    void* cam = Camera_main();
    if (!cam) return false;

    void* camTF   = Component_GetTransform(cam);
    void* ownerTF = Component_GetTransform(owner);
    return camTF && ownerTF && (camTF == ownerTF);
}

struct SpectateDetector {
    void*     lastMatch      = nullptr;
    uint32_t  lastLocalID    = 0;
    double    warmupStartSec = 0.0;
    double    warmupDurSec   = 0.75;  
    int       trueStreak     = 0;
    int       falseStreak    = 0;
    int       requireFrames  = 3;     
    bool      state          = false; 
    void resetWarmup() { warmupStartSec = NowSec(); trueStreak = falseStreak = 0; }
};
static SpectateDetector gSpec;

static bool IsSpectating_Strong_Debounced(void* match) {
    bool matchChanged = (match != gSpec.lastMatch);

    PlayerID localId{};
    uint32_t curLocalID = 0;
    if (match && ReadPlayerID(match, Offsets::LocalPlayerID, localId) && IsValidPlayerID(localId))
        curLocalID = localId.m_ID;

    bool localChanged = (curLocalID != gSpec.lastLocalID);
    if (matchChanged || localChanged) {
        gSpec.lastMatch   = match;
        gSpec.lastLocalID = curLocalID;
        gSpec.resetWarmup();
        gSpec.state = false; 
    }

    if (CameraFirmlyOnOwnerAlive(match)) {
        gSpec.trueStreak = gSpec.falseStreak = 0;
        gSpec.state = false;
    }

    if ((NowSec() - gSpec.warmupStartSec) < gSpec.warmupDurSec)
        return false;

    const bool s_trace  = IsSpectating_ByTraceID_AliveAgnostic(match);
    const bool s_target = IsSpectating_ByObserverTargetFlag(match);   
    const bool s_cam    = IsSpectating_ByCameraDetach_Gated(match);   

    const bool raw = (s_trace || s_target || s_cam);

    if (raw) { gSpec.trueStreak++;  gSpec.falseStreak = 0; }
    else     { gSpec.falseStreak++; gSpec.trueStreak  = 0; }

    const bool prev = gSpec.state;
    if (!prev && gSpec.trueStreak  >= gSpec.requireFrames) gSpec.state = true;
    if ( prev && gSpec.falseStreak >= gSpec.requireFrames) gSpec.state = false;

    return gSpec.state;
}

bool IsTargetInPlayerView(void* player, void* target) {
    Vector3 playerForward = GetForward(Component_GetTransform(Camera_main()));
    Vector3 playerToTarget = Vector3::Normalized(GetHeadPosition(target) - CameraMain(player));
    float angle = RAD2DEG(acos(Vector3::Dot(playerForward, playerToTarget)));

    return angle <= AimbotFOV / 6.0f;
}

static void Transform_INTERNAL_SetPosition(void *player, Vvector3 inn) {
    void (*_Transform_INTERNAL_SetPosition)(void *transform, Vvector3 in) = (void (*)(void *, Vvector3))getRealOffset(Offsets::Transform_INTERNAL_SetPosition); // ATUALIZADA 100%
    _Transform_INTERNAL_SetPosition(player, inn); // private void set_position_Injected(ref Vector3 value) { }
}

static Vector3 Transform_INTERNAL_GetPosition(void *player) {
    Vector3 out = Vector3::Zero();
    void (*_Transform_INTERNAL_GetPosition)(void *transform, Vector3 * out) = (void (*)(void *, Vector3 *))getRealOffset(Offsets::Transform_INTERNAL_GetPosition);
    _Transform_INTERNAL_GetPosition(player, &out);
    return out;
}

bool IsWithinFOV(float x, float y, float centerX, float centerY, float fovRadius) {
    float dx = x - centerX;
    float dy = y - centerY;
    return (dx * dx + dy * dy) <= (fovRadius * fovRadius);
}

Quaternion GetRotationToLocation(Vector3 targetLocation, float y_bias, Vector3 myLoc) {
    Vector3 direction = (targetLocation + Vector3(0, y_bias, 0)) - myLoc;
    return Quaternion::LookRotation(direction, Vector3::Up());
}

static void set_aim(void* player, Quaternion look) {
    typedef void (*tSetAim)(void*, Quaternion);
    static tSetAim fn = (tSetAim)getRealOffset(Offsets::set_aim);
    if (fn && player)
        fn(player, look);
}

void *get_CurrentLocalPlayer() {
    void *(*_get_CurrentLocalPlayer)(void *player) = (void *(*)(void *))getRealOffset(Offsets::get_CurrentLocalPlayer);
    return _get_CurrentLocalPlayer(nullptr);
}