// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// wire_format_lite.cc's, inlined by link-time code generation
__forceinline void WireFormatLite::WriteMessage(int field_number,
                                                const MessageLite& value,
                                                io::CodedOutputStream* output) {
  WriteTag(field_number, WIRETYPE_LENGTH_DELIMITED, output);
  const int size = value.GetCachedSize();
  output->WriteVarint32(size);
  value.SerializeWithCachedSizes(output);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141386310 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field9() const { return field9_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::MessageLite& field11() const { return field11_ != NULL ? *field11_ : *default_instance_->field11_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field12() const { return field12_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_141386310* default_instance_;   // 0x0000000141D21790
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field2_;   // 0x38
    ::google::protobuf::int32 field1_;   // 0x40
    ::google::protobuf::uint32 field3_;   // 0x44
    ::google::protobuf::uint64 field5_;   // 0x48
    ::google::protobuf::uint64 field9_;   // 0x50
    ::google::protobuf::uint32 field4_;   // 0x58
    ::google::protobuf::int32 field12_;   // 0x5C
    ::google::protobuf::MessageLite* field11_;   // 0x60
};

// 0x0000000141386310
void Message_141386310::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional Int32 field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      1, this->field1(), output);
  }

  // optional BytesMaybeAliased field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      2, this->field2(), output);
  }

  // optional UInt32 field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field3(), output);
  }

  // optional UInt32 field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field4(), output);
  }

  // optional UInt64 field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      5, this->field5(), output);
  }

  // optional UInt64 field9 = 9;
  if (has_field9()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      9, this->field9(), output);
  }

  // optional Message field11 = 11;
  if (has_field11()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      11, this->field11(), output);
  }

  // optional Int32 field12 = 12;
  if (has_field12()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      12, this->field12(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
