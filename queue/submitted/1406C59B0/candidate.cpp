// Blizzard ItemDetails::MergeFrom(const ItemDetails&), as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md). The class is a stand-in with the generated fields and accessors, because the real name
// belongs to the MergeFrom(const Message&) overload.
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

struct Message_1406C59B0
{
  const void* vtable_;
  ::google::protobuf::UnknownFieldSet _unknown_fields_;
  ::google::protobuf::uint32 _has_bits_[1];
  mutable int _cached_size_;
  ::google::protobuf::int32 modifier_;
  ::google::protobuf::int32 primary_type_;
  ::google::protobuf::RepeatedField< ::google::protobuf::int32 > secondary_types_;
  int container_;
  ::google::protobuf::uint32 equipped_slot_;
  ::google::protobuf::string* code_;
  ::google::protobuf::uint32 rare_prefix_name_id_;
  ::google::protobuf::uint32 rare_suffix_name_id_;
  ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > magic_prefix_name_id_;
  ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > magic_suffix_name_id_;
  ::google::protobuf::uint32 bonus_prefix_name_id_;
  bool broken_;
  bool ethereal_;
  bool socketed_;
  bool throwable_;
  ::google::protobuf::int32 max_durability_;
  bool durability_;
  bool requires_strength_;
  bool requires_dexterity_;
  bool requires_level_;
  ::google::protobuf::int32 min_level_requirement_;
  ::google::protobuf::int32 strength_mod_required_;
  ::google::protobuf::int32 dexterity_mod_required_;
  ::google::protobuf::uint32 quantity_;
  ::google::protobuf::uint32 cost_;
  ::google::protobuf::int32 base_max_damage_;
  ::google::protobuf::int32 base_min_damage_;

  bool has_modifier() const {
    return (_has_bits_[0] & 0x00000001u) != 0;
  }
  void set_has_modifier() {
    _has_bits_[0] |= 0x00000001u;
  }
  ::google::protobuf::int32 modifier() const {
    return modifier_;
  }
  void set_modifier(::google::protobuf::int32 value) {
    set_has_modifier();
    modifier_ = value;
  }
  bool has_primary_type() const {
    return (_has_bits_[0] & 0x00000002u) != 0;
  }
  void set_has_primary_type() {
    _has_bits_[0] |= 0x00000002u;
  }
  ::google::protobuf::int32 primary_type() const {
    return primary_type_;
  }
  void set_primary_type(::google::protobuf::int32 value) {
    set_has_primary_type();
    primary_type_ = value;
  }
  bool has_container() const {
    return (_has_bits_[0] & 0x00000008u) != 0;
  }
  void set_has_container() {
    _has_bits_[0] |= 0x00000008u;
  }
  ::Blizzard::Telemetry::Fenway::Client::ItemDetails_Container container() const {
    return static_cast< ::Blizzard::Telemetry::Fenway::Client::ItemDetails_Container >(container_);
  }
  void set_container(::Blizzard::Telemetry::Fenway::Client::ItemDetails_Container value) {
    assert(::Blizzard::Telemetry::Fenway::Client::ItemDetails_Container_IsValid(value));
    set_has_container();
    container_ = value;
  }
  bool has_equipped_slot() const {
    return (_has_bits_[0] & 0x00000010u) != 0;
  }
  void set_has_equipped_slot() {
    _has_bits_[0] |= 0x00000010u;
  }
  ::google::protobuf::uint32 equipped_slot() const {
    return equipped_slot_;
  }
  void set_equipped_slot(::google::protobuf::uint32 value) {
    set_has_equipped_slot();
    equipped_slot_ = value;
  }
  bool has_code() const {
    return (_has_bits_[0] & 0x00000020u) != 0;
  }
  void set_has_code() {
    _has_bits_[0] |= 0x00000020u;
  }
  const ::google::protobuf::string& code() const {
    return *code_;
  }
  bool has_rare_prefix_name_id() const {
    return (_has_bits_[0] & 0x00000040u) != 0;
  }
  void set_has_rare_prefix_name_id() {
    _has_bits_[0] |= 0x00000040u;
  }
  ::google::protobuf::uint32 rare_prefix_name_id() const {
    return rare_prefix_name_id_;
  }
  void set_rare_prefix_name_id(::google::protobuf::uint32 value) {
    set_has_rare_prefix_name_id();
    rare_prefix_name_id_ = value;
  }
  bool has_rare_suffix_name_id() const {
    return (_has_bits_[0] & 0x00000080u) != 0;
  }
  void set_has_rare_suffix_name_id() {
    _has_bits_[0] |= 0x00000080u;
  }
  ::google::protobuf::uint32 rare_suffix_name_id() const {
    return rare_suffix_name_id_;
  }
  void set_rare_suffix_name_id(::google::protobuf::uint32 value) {
    set_has_rare_suffix_name_id();
    rare_suffix_name_id_ = value;
  }
  bool has_bonus_prefix_name_id() const {
    return (_has_bits_[0] & 0x00000100u) != 0;
  }
  void set_has_bonus_prefix_name_id() {
    _has_bits_[0] |= 0x00000100u;
  }
  ::google::protobuf::uint32 bonus_prefix_name_id() const {
    return bonus_prefix_name_id_;
  }
  void set_bonus_prefix_name_id(::google::protobuf::uint32 value) {
    set_has_bonus_prefix_name_id();
    bonus_prefix_name_id_ = value;
  }
  bool has_broken() const {
    return (_has_bits_[0] & 0x00000800u) != 0;
  }
  void set_has_broken() {
    _has_bits_[0] |= 0x00000800u;
  }
  bool broken() const {
    return broken_;
  }
  void set_broken(bool value) {
    set_has_broken();
    broken_ = value;
  }
  bool has_ethereal() const {
    return (_has_bits_[0] & 0x00001000u) != 0;
  }
  void set_has_ethereal() {
    _has_bits_[0] |= 0x00001000u;
  }
  bool ethereal() const {
    return ethereal_;
  }
  void set_ethereal(bool value) {
    set_has_ethereal();
    ethereal_ = value;
  }
  bool has_socketed() const {
    return (_has_bits_[0] & 0x00002000u) != 0;
  }
  void set_has_socketed() {
    _has_bits_[0] |= 0x00002000u;
  }
  bool socketed() const {
    return socketed_;
  }
  void set_socketed(bool value) {
    set_has_socketed();
    socketed_ = value;
  }
  bool has_throwable() const {
    return (_has_bits_[0] & 0x00004000u) != 0;
  }
  void set_has_throwable() {
    _has_bits_[0] |= 0x00004000u;
  }
  bool throwable() const {
    return throwable_;
  }
  void set_throwable(bool value) {
    set_has_throwable();
    throwable_ = value;
  }
  bool has_durability() const {
    return (_has_bits_[0] & 0x00008000u) != 0;
  }
  void set_has_durability() {
    _has_bits_[0] |= 0x00008000u;
  }
  bool durability() const {
    return durability_;
  }
  void set_durability(bool value) {
    set_has_durability();
    durability_ = value;
  }
  bool has_max_durability() const {
    return (_has_bits_[0] & 0x00010000u) != 0;
  }
  void set_has_max_durability() {
    _has_bits_[0] |= 0x00010000u;
  }
  ::google::protobuf::int32 max_durability() const {
    return max_durability_;
  }
  void set_max_durability(::google::protobuf::int32 value) {
    set_has_max_durability();
    max_durability_ = value;
  }
  bool has_requires_strength() const {
    return (_has_bits_[0] & 0x00020000u) != 0;
  }
  void set_has_requires_strength() {
    _has_bits_[0] |= 0x00020000u;
  }
  bool requires_strength() const {
    return requires_strength_;
  }
  void set_requires_strength(bool value) {
    set_has_requires_strength();
    requires_strength_ = value;
  }
  bool has_requires_dexterity() const {
    return (_has_bits_[0] & 0x00040000u) != 0;
  }
  void set_has_requires_dexterity() {
    _has_bits_[0] |= 0x00040000u;
  }
  bool requires_dexterity() const {
    return requires_dexterity_;
  }
  void set_requires_dexterity(bool value) {
    set_has_requires_dexterity();
    requires_dexterity_ = value;
  }
  bool has_requires_level() const {
    return (_has_bits_[0] & 0x00080000u) != 0;
  }
  void set_has_requires_level() {
    _has_bits_[0] |= 0x00080000u;
  }
  bool requires_level() const {
    return requires_level_;
  }
  void set_requires_level(bool value) {
    set_has_requires_level();
    requires_level_ = value;
  }
  bool has_min_level_requirement() const {
    return (_has_bits_[0] & 0x00100000u) != 0;
  }
  void set_has_min_level_requirement() {
    _has_bits_[0] |= 0x00100000u;
  }
  ::google::protobuf::int32 min_level_requirement() const {
    return min_level_requirement_;
  }
  void set_min_level_requirement(::google::protobuf::int32 value) {
    set_has_min_level_requirement();
    min_level_requirement_ = value;
  }
  bool has_strength_mod_required() const {
    return (_has_bits_[0] & 0x00200000u) != 0;
  }
  void set_has_strength_mod_required() {
    _has_bits_[0] |= 0x00200000u;
  }
  ::google::protobuf::int32 strength_mod_required() const {
    return strength_mod_required_;
  }
  void set_strength_mod_required(::google::protobuf::int32 value) {
    set_has_strength_mod_required();
    strength_mod_required_ = value;
  }
  bool has_dexterity_mod_required() const {
    return (_has_bits_[0] & 0x00400000u) != 0;
  }
  void set_has_dexterity_mod_required() {
    _has_bits_[0] |= 0x00400000u;
  }
  ::google::protobuf::int32 dexterity_mod_required() const {
    return dexterity_mod_required_;
  }
  void set_dexterity_mod_required(::google::protobuf::int32 value) {
    set_has_dexterity_mod_required();
    dexterity_mod_required_ = value;
  }
  bool has_quantity() const {
    return (_has_bits_[0] & 0x00800000u) != 0;
  }
  void set_has_quantity() {
    _has_bits_[0] |= 0x00800000u;
  }
  ::google::protobuf::uint32 quantity() const {
    return quantity_;
  }
  void set_quantity(::google::protobuf::uint32 value) {
    set_has_quantity();
    quantity_ = value;
  }
  bool has_cost() const {
    return (_has_bits_[0] & 0x01000000u) != 0;
  }
  void set_has_cost() {
    _has_bits_[0] |= 0x01000000u;
  }
  ::google::protobuf::uint32 cost() const {
    return cost_;
  }
  void set_cost(::google::protobuf::uint32 value) {
    set_has_cost();
    cost_ = value;
  }
  bool has_base_max_damage() const {
    return (_has_bits_[0] & 0x02000000u) != 0;
  }
  void set_has_base_max_damage() {
    _has_bits_[0] |= 0x02000000u;
  }
  ::google::protobuf::int32 base_max_damage() const {
    return base_max_damage_;
  }
  void set_base_max_damage(::google::protobuf::int32 value) {
    set_has_base_max_damage();
    base_max_damage_ = value;
  }
  bool has_base_min_damage() const {
    return (_has_bits_[0] & 0x04000000u) != 0;
  }
  void set_has_base_min_damage() {
    _has_bits_[0] |= 0x04000000u;
  }
  ::google::protobuf::int32 base_min_damage() const {
    return base_min_damage_;
  }
  void set_base_min_damage(::google::protobuf::int32 value) {
    set_has_base_min_damage();
    base_min_damage_ = value;
  }

  const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
  ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
  void MergeFrom(const Message_1406C59B0& from);
};

struct RepeatedField_1406C5E70
{
  void MergeFrom(const RepeatedField_1406C5E70& other);   // 0x00000001406C5E70
};

// A string field's set_ as link-time code generation inlined it: the string's operator new and constructor, and
// string::assign(const string&)
static __forceinline void SetString(::google::protobuf::string*& pField, const ::google::protobuf::string& tValue)
{
  if (pField == &::google::protobuf::internal::GetEmptyStringAlreadyInited())
    pField = new ::google::protobuf::string;
  ::google::protobuf::string* pString = pField;
  if (pString != &tValue)
    pString->assign(tValue.data(), tValue.size());
}

// 0x00000001406C59B0
#line 1319 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\common_item_detailed_state.pb.cc"
void Message_1406C59B0::MergeFrom(const Message_1406C59B0& from) {
  GOOGLE_CHECK_NE(&from, this);
  reinterpret_cast<RepeatedField_1406C5E70*>(&secondary_types_)->MergeFrom(reinterpret_cast<const RepeatedField_1406C5E70&>(from.secondary_types_));
  reinterpret_cast<RepeatedField_1406C5E70*>(&magic_prefix_name_id_)->MergeFrom(reinterpret_cast<const RepeatedField_1406C5E70&>(from.magic_prefix_name_id_));
  reinterpret_cast<RepeatedField_1406C5E70*>(&magic_suffix_name_id_)->MergeFrom(reinterpret_cast<const RepeatedField_1406C5E70&>(from.magic_suffix_name_id_));
  if (from._has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    if (from.has_modifier()) {
      set_modifier(from.modifier());
    }
    if (from.has_primary_type()) {
      set_primary_type(from.primary_type());
    }
    if (from.has_container()) {
      set_container(from.container());
    }
    if (from.has_equipped_slot()) {
      set_equipped_slot(from.equipped_slot());
    }
    if (from.has_code()) {
      const ::google::protobuf::string& tValue = from.code();
      set_has_code();
      SetString(code_, tValue);
    }
    if (from.has_rare_prefix_name_id()) {
      set_rare_prefix_name_id(from.rare_prefix_name_id());
    }
    if (from.has_rare_suffix_name_id()) {
      set_rare_suffix_name_id(from.rare_suffix_name_id());
    }
  }
  if (from._has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    if (from.has_bonus_prefix_name_id()) {
      set_bonus_prefix_name_id(from.bonus_prefix_name_id());
    }
    if (from.has_broken()) {
      set_broken(from.broken());
    }
    if (from.has_ethereal()) {
      set_ethereal(from.ethereal());
    }
    if (from.has_socketed()) {
      set_socketed(from.socketed());
    }
    if (from.has_throwable()) {
      set_throwable(from.throwable());
    }
    if (from.has_durability()) {
      set_durability(from.durability());
    }
  }
  if (from._has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    if (from.has_max_durability()) {
      set_max_durability(from.max_durability());
    }
    if (from.has_requires_strength()) {
      set_requires_strength(from.requires_strength());
    }
    if (from.has_requires_dexterity()) {
      set_requires_dexterity(from.requires_dexterity());
    }
    if (from.has_requires_level()) {
      set_requires_level(from.requires_level());
    }
    if (from.has_min_level_requirement()) {
      set_min_level_requirement(from.min_level_requirement());
    }
    if (from.has_strength_mod_required()) {
      set_strength_mod_required(from.strength_mod_required());
    }
    if (from.has_dexterity_mod_required()) {
      set_dexterity_mod_required(from.dexterity_mod_required());
    }
    if (from.has_quantity()) {
      set_quantity(from.quantity());
    }
  }
  if (from._has_bits_[24 / 32] & (0xffu << (24 % 32))) {
    if (from.has_cost()) {
      set_cost(from.cost());
    }
    if (from.has_base_max_damage()) {
      set_base_max_damage(from.base_max_damage());
    }
    if (from.has_base_min_damage()) {
      set_base_min_damage(from.base_min_damage());
    }
  }
  mutable_unknown_fields()->MergeFrom(from.unknown_fields());
}
