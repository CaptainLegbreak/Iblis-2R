// bgs::protocol::v2::Variant::MergeFrom(const Variant&), as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md). The class is a stand-in with the generated fields, because the real name belongs to the
// MergeFrom(const Message&) overload.
#include "bgs/low/pb/client/api/client/v2/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// The setters retail keeps out of line
struct Message_1410C0BD0;
void sub_00000001410C0BD0(Message_1410C0BD0* pThis, bool bValue);   // 0x00000001410C0BD0
struct Message_140BE2640;
struct String_140BE2640;
void sub_0000000140BE2640(Message_140BE2640* pThis, String_140BE2640* pValue);   // 0x0000000140BE2640
struct Message_140BE5520;
struct String_140BE5520;
void sub_0000000140BE5520(Message_140BE5520* pThis, String_140BE5520* pValue);   // 0x0000000140BE5520
struct Message_140BB4FB0
{
  void SetText(const String_1400357E0& tText);   // 0x0000000140BB4FB0
};
struct Message_140BB5230
{
  void sub_0000000140BB5230(const String_1400357E0& tText);   // 0x0000000140BB5230
};

struct Message_141143280
{
  enum TypeCase { TYPE_NOT_SET = 0, kBoolValue = 1, kIntValue = 2, kFloatValue = 3, kStringValue = 4, kBlobValue = 5, kUintValue = 6 };

  const void* vtable_;                                 // 0x00
  ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
  ::google::protobuf::uint32 _has_bits_[1];            // 0x10
  mutable int _cached_size_;                           // 0x14
  union TypeUnion {
    bool bool_value_;
    ::google::protobuf::int64 int_value_;
    double float_value_;
    ::google::protobuf::string* string_value_;
    ::google::protobuf::string* blob_value_;
    ::google::protobuf::uint64 uint_value_;
  } type_;                                             // 0x18
  ::google::protobuf::uint32 _oneof_case_[1];          // 0x20

  TypeCase type_case() const { return TypeCase(_oneof_case_[0]); }
  // Variant::clear_type() (0x0000000141142880), inlined
  __forceinline void clear_type() {
    switch (type_case()) {
      case kStringValue: {
        delete type_.string_value_;
        break;
      }
      case kBlobValue: {
        delete type_.blob_value_;
        break;
      }
      default: break;
    }
    _oneof_case_[0] = TYPE_NOT_SET;
  }
  void set_float_value(double value) {
    if (type_case() != kFloatValue) {
      clear_type();
      _oneof_case_[0] = kFloatValue;
    }
    type_.float_value_ = value;
  }
  void MergeFrom(const Message_141143280& from);
};

// 0x0000000141143280
#line 584 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\attribute_types.pb.cc"
void Message_141143280::MergeFrom(const Message_141143280& from) {
  GOOGLE_CHECK_NE(&from, this);
  switch (from.type_case()) {
    case kBoolValue: {
      sub_00000001410C0BD0(reinterpret_cast<Message_1410C0BD0*>(this), from.type_.bool_value_);
      break;
    }
    case kIntValue: {
      sub_0000000140BE2640(reinterpret_cast<Message_140BE2640*>(this), reinterpret_cast<String_140BE2640*>(from.type_.int_value_));
      break;
    }
    case kFloatValue: {
      set_float_value(from.type_.float_value_);
      break;
    }
    case kStringValue: {
      reinterpret_cast<Message_140BB4FB0*>(this)->SetText(*from.type_.string_value_);
      break;
    }
    case kBlobValue: {
      reinterpret_cast<Message_140BB5230*>(this)->sub_0000000140BB5230(*from.type_.blob_value_);
      break;
    }
    case kUintValue: {
      sub_0000000140BE5520(reinterpret_cast<Message_140BE5520*>(this), reinterpret_cast<String_140BE5520*>(from.type_.uint_value_));
      break;
    }
    case TYPE_NOT_SET: {
      break;
    }
  }
  _unknown_fields_.MergeFrom(from._unknown_fields_);
}
