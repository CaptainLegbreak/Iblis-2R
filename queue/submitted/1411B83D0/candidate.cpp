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

class Message_1411C25D0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411C25D0>(int field_number, const Message_1411C25D0& value, uint8* target);   // 0x00000001411C24E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411AE1E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411AE1E0>(int field_number, const Message_1411AE1E0& value, uint8* target);   // 0x00000001411AE110
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411B8580 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411C25D0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::int32 field_40() const { return field_40_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const Message_1411AE1E0& field_48() const { return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_44() const { return field_44_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field_50() const { return *field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411B8580* default_instance_;   // 0x0000000141E0FAD0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411C25D0* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::uint32 field_24_;   // 0x24
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::int32 field_40_;   // 0x40
    bool field_44_;   // 0x44
    Message_1411AE1E0* field_48_;   // 0x48
    ::google::protobuf::string* field_50_;   // 0x50
    ::google::protobuf::string* field_58_;   // 0x58
};

// 0x00000001411B83D0
::google::protobuf::uint8* Message_1411B8580::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_1411C25D0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional fixed32 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(2, this->field_20(), target);
  }

  // optional fixed32 field_24 = 3;
  if (has_field_24()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(3, this->field_24(), target);
  }

  // optional string field_28 = 4;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(4, this->field_28(), target);
  }

  // optional int32 field_40 = 5;
  if (has_field_40()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(5, this->field_40(), target);
  }

  // optional string field_30 = 6;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(6, this->field_30(), target);
  }

  // optional string field_38 = 7;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(7, this->field_38(), target);
  }

  // optional .Message_1411AE1E0 field_48 = 8;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        8, this->field_48(), target);
  }

  // optional bool field_44 = 9;
  if (has_field_44()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->field_44(), target);
  }

  // optional string field_50 = 10;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(10, this->field_50(), target);
  }

  // optional string field_58 = 11;
  if (has_field_58()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(11, this->field_58(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
