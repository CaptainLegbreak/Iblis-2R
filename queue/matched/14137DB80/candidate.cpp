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

class Message_14137DB80 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field1() const { return field1_; }
    inline int field2_size() const { return field2_.size(); }
    inline const ::google::protobuf::MessageLite& field2(int index) const { return field2_.Get(index); }
    inline int field3_size() const { return field3_.size(); }
    inline const ::google::protobuf::MessageLite& field3(int index) const { return field3_.Get(index); }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field5() const { return field5_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field1_;   // 0x38
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field2_;   // 0x40
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field3_;   // 0x58
    bool field4_;   // 0x70
    ::google::protobuf::uint32 field5_;   // 0x74
};

// 0x000000014137DB80
void Message_14137DB80::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional UInt64 field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      1, this->field1(), output);
  }

  // repeated Message field2 = 2;
  for (int i = 0; i < this->field2_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      2, this->field2(i), output);
  }

  // repeated Message field3 = 3;
  for (int i = 0; i < this->field3_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      3, this->field3(i), output);
  }

  // optional Bool field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      4, this->field4(), output);
  }

  // optional UInt32 field5 = 5;
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      5, this->field5(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
