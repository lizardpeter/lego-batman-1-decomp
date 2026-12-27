#pragma once

// An editor object that is a scene's special (RTTI .?AVSpecialObject@@, vtable
// 0x90b064). Include it after Placeable, of which unk_0079e2d0.cpp has a copy.

#include "../../nu2api/nu3d/nuspecial.h"

class SpecialObject : public Placeable { // size 0x24
public:
  SpecialObject();
  virtual const char *GetName() const;
  virtual f32 GetRadius() const;
  virtual void GetInitialTransform(struct VuMtx *out) const;
  virtual void SetInitialTransform(const struct VuMtx *matrix);
  virtual void GetCurrentTransform(struct VuMtx *out) const;
  virtual void SetCurrentTransform(const struct VuMtx *matrix);
  virtual void GetInitialPosition(struct VuVec *out) const;
  virtual void SetInitialPosition(const struct VuVec *position);
  virtual void GetCurrentPosition(struct VuVec *out) const;
  virtual void SetCurrentPosition(const struct VuVec *position);
  virtual void Render(const struct VuMtx *matrix) const;
  virtual nuhspecial_s *GetSpecial();
  virtual i32 Exists();
  virtual i32 GetNumMtls();
  virtual void *GetMtl(i32 index);
  virtual i32 GetVisibility() const;
  virtual void SetVisibility(i32 visible);
  virtual i32 GetCollision() const;
  virtual void SetCollision(i32 enabled);

  nuhspecial_s special; // 0x18
};
