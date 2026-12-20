// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14120F2C0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14118E2B0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14118E2B0>(const Message_14118E2B0& value);   // 0x000000014118E530
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_000000014118E2B0(::google::protobuf::io::CodedInputStream* input, Message_14118E2B0* value);   // 0x000000014118E2B0

// the message whose vtable at slot 0 has 0x000000014120F140 (its deleting destructor)
class Object_14120F140 : public ::google::protobuf::Message
{
public:
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118E2B0& field12() const {
      return field12_ != NULL ? *field12_ : *default_instance_->field12_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14120F140* default_instance_;   // 0x0000000141E0FEC0
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_14118E2B0* GetChild();   // 0x0000000140C356E0

    Object_14120F140();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014120F2C0
    int ByteSize() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E2B0* field12_;
};

// 0x000000014120F4C0
int Object_14120F140::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_14118E2B0 field12 = 12;
    if (has_field12()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field12());
    }

  }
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
