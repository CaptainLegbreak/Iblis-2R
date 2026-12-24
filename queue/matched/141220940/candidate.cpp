// A protobuf 2.6 generated message's ByteSize
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

// the message's extensions: google::protobuf::internal::ExtensionSet
class Extensions
{
public:
    int ByteSize() const;   // 0x0000000140A32D00
private:
    char aUnknown00[0x28];
};

class Message_14121A540 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14121A540>(const Message_14121A540& value);   // 0x000000014121A540
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141220940 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14121A540& field_48() const {
      return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_;
    }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14121A540& field_50() const {
      return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_;
    }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_60() const { return *field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_68() const { return *field_68_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_70() const { return field_70_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field_78() const { return field_78_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141220940* default_instance_;   // 0x0000000141D21260
    int ByteSize() const;
private:
    Extensions _extensions_;
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown040[0x48 - 0x40];
    Message_14121A540* field_48_;   // 0x48
    Message_14121A540* field_50_;   // 0x50
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::string* field_60_;   // 0x60
    ::google::protobuf::string* field_68_;   // 0x68
    ::google::protobuf::uint64 field_70_;   // 0x70
    ::google::protobuf::uint64 field_78_;   // 0x78
};

// 0x0000000141220940
int Message_141220940::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed64
    if (has_bit0()) {
      total_size += 1 + 8;
    }

    // optional .Message_14121A540
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_48());
    }

    // optional .Message_14121A540
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_50());
    }

    // optional string
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_58());
    }

    // optional string
    if (has_field_60()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_60());
    }

    // optional string
    if (has_field_68()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_68());
    }

    // optional uint64
    if (has_field_70()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_70());
    }

    // optional uint64
    if (has_field_78()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_78());
    }

  }
  total_size += _extensions_.ByteSize();

  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
