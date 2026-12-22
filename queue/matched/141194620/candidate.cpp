// bgs::protocol::presence::v1::FieldOperation::~FieldOperation, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FieldOperation* FieldOperation_default_instance_;   // 0x0000000141E0F948
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::presence::v1::FieldOperation::SharedDtor() {
  if (this != FieldOperation_default_instance_) {
    delete field_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::FieldOperation::~FieldOperation() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.FieldOperation)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::presence::v1::FieldOperation::FieldOperation() {}

// 0x0000000141194620 thunk vdtor:bgs::protocol::presence::v1::FieldOperation
