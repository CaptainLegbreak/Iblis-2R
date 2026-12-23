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

class Message_141190260 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141190260>(int field_number, const Message_141190260& value, uint8* target);   // 0x00000001411900E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411903C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411903C0>(int field_number, const Message_1411903C0& value, uint8* target);   // 0x00000001411901C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1412A1E00 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118E1C0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_30() const { return field_30_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_40() const { return field_40_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_141190260& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline bool has_field_41() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_41() const { return field_41_; }
    inline bool has_field_42() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_42() const { return field_42_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const Message_1411903C0& field_48() const { return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_; }
    inline bool has_field_43() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool field_43() const { return field_43_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool field_44() const { return field_44_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1412A1E00* default_instance_;   // 0x0000000141E10460
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E1C0* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint64 field_28_;   // 0x28
    ::google::protobuf::uint64 field_30_;   // 0x30
    Message_141190260* field_38_;   // 0x38
    bool field_40_;   // 0x40
    bool field_41_;   // 0x41
    bool field_42_;   // 0x42
    bool field_43_;   // 0x43
    bool field_44_;   // 0x44
    Message_1411903C0* field_48_;   // 0x48
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::string* field_58_;   // 0x58
};

// 0x00000001412A1C20
::google::protobuf::uint8* Message_1412A1E00::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_14118E1C0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(2, this->field_20(), target);
  }

  // optional uint64 field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(3, this->field_28(), target);
  }

  // optional uint64 field_30 = 4;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(4, this->field_30(), target);
  }

  // optional bool field_40 = 5;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_40(), target);
  }

  // optional .Message_141190260 field_38 = 6;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->field_38(), target);
  }

  // optional bool field_41 = 7;
  if (has_field_41()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_41(), target);
  }

  // optional bool field_42 = 8;
  if (has_field_42()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->field_42(), target);
  }

  // optional .Message_1411903C0 field_48 = 9;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        9, this->field_48(), target);
  }

  // optional bool field_43 = 10;
  if (has_field_43()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(10, this->field_43(), target);
  }

  // optional uint64 field_50 = 11;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(11, this->field_50(), target);
  }

  // optional string field_58 = 12;
  if (has_field_58()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(12, this->field_58(), target);
  }

  // optional bool field_44 = 13;
  if (has_field_44()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(13, this->field_44(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
