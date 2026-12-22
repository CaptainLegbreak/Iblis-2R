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

namespace google {
namespace protobuf {
namespace internal {
namespace {

// WireFormatLite::WriteFixed64ToArray, out of line in the image (as in wire_format_lite_array_ltcg.h).
// 0x0000000140A6C790
__declspec(noinline) uint8* WireFormatLite_WriteFixed64ToArray(int field_number, uint64 value, uint8* target) {
  return Inline_WriteFixed64ToArray(field_number, value, target);
}

}  // namespace
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14129EFA0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14129EFA0>(int field_number, const Message_14129EFA0& value, uint8* target);   // 0x000000014129EFA0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

struct ExtensionSet_1412A5CC0
{
    char aData[0x28];
};
// ExtensionSet::SerializeWithCachedSizesToArray: writes the extensions whose field numbers fall in [nStart, nEnd)
::google::protobuf::uint8* sub_0000000140AB2E30(const ExtensionSet_1412A5CC0* pSet, int nStart, int nEnd, ::google::protobuf::uint8* target);   // 0x0000000140AB2E30
// iblis: differs ExtensionSet::SerializeWithCachedSizesToArray with protobuf's own types; the tree has it on a buffer of its own

class Message_1412A5320 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14129EFA0& field2() const { return field2_ != NULL ? *field2_ : *default_instance_->field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14129EFA0& field3() const { return field3_ != NULL ? *field3_ : *default_instance_->field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field8() const { return field8_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1412A5320* default_instance_;   // 0x0000000141E10488
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
private:
    ExtensionSet_1412A5CC0 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    mutable int _cached_size_;   // 0x3C
    ::google::protobuf::uint64 field1_;   // 0x40
    Message_14129EFA0* field2_;   // 0x48
    Message_14129EFA0* field3_;   // 0x50
    ::google::protobuf::string* field4_;   // 0x58
    ::google::protobuf::string* field5_;   // 0x60
    ::google::protobuf::string* field6_;   // 0x68
    ::google::protobuf::uint64 field7_;   // 0x70
    ::google::protobuf::uint64 field8_;   // 0x78
};

// 0x00000001412A5320
::google::protobuf::uint8* Message_1412A5320::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional field 1
  if (has_field1()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed64ToArray(1, this->field1(), target);
  }

  // optional field 2
  if (has_field2()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(2, this->field2(), target);
  }

  // optional field 3
  if (has_field3()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(3, this->field3(), target);
  }

  // optional field 4
  if (has_field4()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(4, this->field4(), target);
  }

  // optional field 5
  if (has_field5()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(5, this->field5(), target);
  }

  // optional field 6
  if (has_field6()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(6, this->field6(), target);
  }

  // optional field 7
  if (has_field7()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(7, this->field7(), target);
  }

  // optional field 8
  if (has_field8()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(8, this->field8(), target);
  }

  // Extension range [100, 10000)
  target = sub_0000000140AB2E30(&_extensions_, 100, 10000, target);

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
