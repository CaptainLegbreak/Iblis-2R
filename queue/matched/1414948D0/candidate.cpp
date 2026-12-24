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

class Message_1414948D0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field20() const { return *field20_; }
    inline bool has_field30() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field30() const { return field30_; }
    inline bool has_field40() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field40() const { return field40_; }
    inline bool has_field50() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field50() const { return *field50_; }
    inline bool has_field60() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field60() const { return *field60_; }
    inline bool has_field70() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field70() const { return *field70_; }
    inline bool has_field110() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field110() const { return field110_; }
    inline bool has_field130() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::string& field130() const { return *field130_; }
    inline int field140_size() const { return field140_.size(); }
    inline const ::google::protobuf::MessageLite& field140(int index) const { return field140_.Get(index); }
    inline bool has_field150() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field150() const { return *field150_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field10_;   // 0x38
    ::google::protobuf::string* field20_;   // 0x40
    ::google::protobuf::uint64 field30_;   // 0x48
    ::google::protobuf::string* field50_;   // 0x50
    ::google::protobuf::string* field60_;   // 0x58
    ::google::protobuf::int32 field40_;   // 0x60
    ::google::protobuf::int32 field110_;   // 0x64
    ::google::protobuf::string* field70_;   // 0x68
    ::google::protobuf::string* field130_;   // 0x70
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite > field140_;   // 0x78
    ::google::protobuf::string* field150_;   // 0x90
};

// 0x00000001414948D0
void Message_1414948D0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional StringMaybeAliased field10 = 10;
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      10, this->field10(), output);
  }

  // optional StringMaybeAliased field20 = 20;
  if (has_field20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      20, this->field20(), output);
  }

  // optional UInt64 field30 = 30;
  if (has_field30()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      30, this->field30(), output);
  }

  // optional Int32 field40 = 40;
  if (has_field40()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      40, this->field40(), output);
  }

  // optional StringMaybeAliased field50 = 50;
  if (has_field50()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      50, this->field50(), output);
  }

  // optional StringMaybeAliased field60 = 60;
  if (has_field60()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      60, this->field60(), output);
  }

  // optional StringMaybeAliased field70 = 70;
  if (has_field70()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      70, this->field70(), output);
  }

  // optional Int32 field110 = 110;
  if (has_field110()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      110, this->field110(), output);
  }

  // optional StringMaybeAliased field130 = 130;
  if (has_field130()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      130, this->field130(), output);
  }

  // repeated Message field140 = 140;
  for (int i = 0; i < this->field140_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      140, this->field140(i), output);
  }

  // optional StringMaybeAliased field150 = 150;
  if (has_field150()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      150, this->field150(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
