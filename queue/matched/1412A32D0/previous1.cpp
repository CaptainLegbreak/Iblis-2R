// A protobuf 2.6 generated message's SerializeWithCachedSizesToArray
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_141190260 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint32 field_28_;   // 0x28
};

__forceinline ::google::protobuf::uint8* Message_141190260::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(1, this->field_18(), target);
  }

  // optional uint32 field_28 = 2;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_28(), target);
  }

  // optional string field_20 = 3;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_20(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141190260>(int field_number, const Message_141190260& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141190260::GetCachedSize(), target);
  return value.Message_141190260::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14118E1C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118E1C0>(int field_number, const Message_14118E1C0& value, uint8* target);   // 0x000000014118E0E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1412A3540_30 : public ::google::protobuf::Message
{
public:
    inline bool has_case1() const { return union_18_case_ == 1; }
    inline const Message_14118E1C0& case1() const { return *union_18_.case1_; }
    inline bool has_case2() const { return union_18_case_ == 2; }
    inline ::google::protobuf::uint32 case2() const { return union_18_.case2_; }
    inline bool has_case3() const { return union_18_case_ == 3; }
    inline const ::google::protobuf::string& case3() const { return *union_18_.case3_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { Message_14118E1C0* case1_; ::google::protobuf::uint32 case2_; ::google::protobuf::string* case3_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

__forceinline ::google::protobuf::uint8* Message_1412A3540_30::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_14118E1C0 case1 = 1;
  if (has_case1()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->case1(), target);
  }

  // optional fixed32 case2 = 2;
  if (has_case2()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(2, this->case2(), target);
  }

  // optional string case3 = 3;
  if (has_case3()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->case3(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1412A3540_30>(int field_number, const Message_1412A3540_30& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1412A3540_30::GetCachedSize(), target);
  return value.Message_1412A3540_30::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1412A3540 : public ::google::protobuf::Message
{
public:
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_141190260& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_24() const { return field_24_; }
    inline bool has_field_25() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_25() const { return field_25_; }
    inline bool has_field_26() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_26() const { return field_26_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const Message_1412A3540_30& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_27() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_27() const { return field_27_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1412A3540* default_instance_;   // 0x0000000141E10450
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141190260* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
    bool field_24_;   // 0x24
    bool field_25_;   // 0x25
    bool field_26_;   // 0x26
    bool field_27_;   // 0x27
    ::google::protobuf::uint64 field_28_;   // 0x28
    Message_1412A3540_30* field_30_;   // 0x30
    ::google::protobuf::uint32 field_38_;   // 0x38
};

// 0x00000001412A32D0
::google::protobuf::uint8* Message_1412A3540::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_20 = 3;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->field_20(), target);
  }

  // optional .Message_141190260 field_18 = 4;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_18(), target);
  }

  // optional bool field_24 = 5;
  if (has_field_24()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_24(), target);
  }

  // optional bool field_25 = 6;
  if (has_field_25()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_25(), target);
  }

  // optional bool field_26 = 7;
  if (has_field_26()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_26(), target);
  }

  // optional uint64 field_28 = 8;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(8, this->field_28(), target);
  }

  // optional .Message_1412A3540_30 field_30 = 9;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        9, this->field_30(), target);
  }

  // optional fixed32 field_38 = 10;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(10, this->field_38(), target);
  }

  // optional bool field_27 = 11;
  if (has_field_27()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->field_27(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
