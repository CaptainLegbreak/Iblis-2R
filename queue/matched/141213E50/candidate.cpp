// A protobuf 2.6 generated message's ByteSize: its repeated sub-message field 1 (each sized by the out-of-line
// MessageSizeNoVirtual 0x141115460), its extensions and any unknown fields; caches the total.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141114550 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141114550>(const Message_141114550& value);   // 0x0000000141115460
}  // namespace internal
}  // namespace protobuf
}  // namespace google

unsigned sub_0000000140A32D00(void*); // 0x0000000140A32D00

struct ExtensionSet_141213E50
{
    char aData[0x28];

    int ByteSize() const { return (int)sub_0000000140A32D00((void*)this); }
};

class Message_141213E50
{
public:
    inline int items_size() const { return items_.size(); }
    inline const Message_141114550& items(int index) const { return items_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    void* pVtbl;                                                        // 0x00
    ExtensionSet_141213E50 _extensions_;                                // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;               // 0x30
    ::google::protobuf::uint32 _has_bits_[1];                           // 0x38
    mutable int _cached_size_;                                          // 0x3c
    ::google::protobuf::RepeatedPtrField< Message_141114550 > items_;   // 0x40
};

// 0x0000000141213E50
int Message_141213E50::ByteSize() const {
  int total_size = 0;

  // repeated .Message_141114550 items = 1;
  total_size += 1 * this->items_size();
  for (int i = 0; i < this->items_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->items(i));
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
