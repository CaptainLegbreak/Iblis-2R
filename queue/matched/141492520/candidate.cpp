// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_141492520 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field20() const { return *field20_; }
    inline bool has_field30() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field30() const { return field30_; }
    inline bool has_field50() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field50() const { return *field50_; }
    inline bool has_field60() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field60() const { return *field60_; }
    inline bool has_field70() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field70() const { return *field70_; }
    inline bool has_field200() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field200() const { return *field200_; }
    inline bool has_field201() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field201() const { return field201_; }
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
    ::google::protobuf::string* field70_;   // 0x60
    ::google::protobuf::string* field200_;   // 0x68
    ::google::protobuf::int32 field201_;   // 0x70
};

// 0x0000000141492520
void Message_141492520::SerializeWithCachedSizes(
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

  // optional StringMaybeAliased field200 = 200;
  if (has_field200()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      200, this->field200(), output);
  }

  // optional Int32 field201 = 201;
  if (has_field201()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      201, this->field201(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
