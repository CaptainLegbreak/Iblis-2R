// A protobuf 2.6 generated message's SerializeWithCachedSizesToArray as protoc 2.6.1 writes it, for a message with an
// extension range.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_141115360 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141115360>(int field_number, const Message_141115360& value, uint8* target);   // 0x0000000141115360
}  // namespace internal
}  // namespace protobuf
}  // namespace google

struct ExtensionSet_141221170
{
    char aData[0x28];
};
// ExtensionSet::SerializeWithCachedSizesToArray: writes the extensions whose field numbers fall in [nStart, nEnd)
::google::protobuf::uint8* sub_0000000140A39040(const ExtensionSet_141221170* pSet, int nStart, int nEnd, ::google::protobuf::uint8* target);   // 0x0000000140A39040
// iblis: differs ExtensionSet::SerializeWithCachedSizesToArray with protobuf's own types; the tree has it on a buffer of its own

class Message_1412207D0 : public ::google::protobuf::Message
{
public:
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x00000001412207D0
    // iblis: differs this is the message's SerializeWithCachedSizesToArray (slot 10 of its vtable), called directly
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ExtensionSet_141221170 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    mutable int _cached_size_;   // 0x3C
};

class Message_141217560 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline int field3_size() const { return field3_.size(); }
    inline const Message_141115360& field3(int index) const { return field3_.Get(index); }
    inline int field4_size() const { return field4_.size(); }
    inline const Message_1412207D0& field4(int index) const { return field4_.Get(index); }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field8() const { return *field8_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field11() const { return field11_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool field13() const { return field13_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
private:
    ExtensionSet_141221170 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    mutable int _cached_size_;   // 0x3C
    ::google::protobuf::uint32 field1_;   // 0x40
    ::google::protobuf::uint32 field2_;   // 0x44
    ::google::protobuf::RepeatedPtrField< Message_141115360 > field3_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Message_1412207D0 > field4_;   // 0x60
    ::google::protobuf::uint32 field6_;   // 0x78
    ::google::protobuf::int32 field7_;   // 0x7C
    ::google::protobuf::string* field8_;   // 0x80
    ::google::protobuf::string* field10_;   // 0x88
    ::google::protobuf::uint32 field11_;   // 0x90
    bool field13_;   // 0x94
};

// 0x0000000141217560
::google::protobuf::uint8* Message_141217560::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional field 1
  if (has_field1()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field1(), target);
  }

  // optional field 2
  if (has_field2()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field2(), target);
  }

  // repeated field 3
  for (int i = 0; i < this->field3_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(3, this->field3(i), target);
  }

  // repeated field 4
  for (int i = 0; i < this->field4_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(4, this->field4(i), target);
  }

  // optional field 6
  if (has_field6()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(6, this->field6(), target);
  }

  // optional field 7
  if (has_field7()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(7, this->field7(), target);
  }

  // optional field 8
  if (has_field8()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(8, this->field8(), target);
  }

  // optional field 10
  if (has_field10()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(10, this->field10(), target);
  }

  // optional field 11
  if (has_field11()) {
    target = ::google::protobuf::internal::Inline_WriteFixed32ToArray(11, this->field11(), target);
  }

  // optional field 13
  if (has_field13()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(13, this->field13(), target);
  }

  // Extension range [100, 10000)
  target = sub_0000000140A39040(&_extensions_, 100, 10000, target);

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
