#pragma once

#include "RNUITextViewShadowNode.h"

#include <react/renderer/core/ConcreteComponentDescriptor.h>
#include <react/renderer/componentregistry/ComponentDescriptorProviderRegistry.h>
#include <react/renderer/textlayoutmanager/TextLayoutManager.h>

namespace facebook::react {

/*
 * Hands every node one TextLayoutManager, the way React Native's
 * BaseParagraphComponentDescriptor does, so measurements share its caches.
 */
class RNUITextViewComponentDescriptor final
    : public ConcreteComponentDescriptor<RNUITextViewShadowNode> {
 public:
  explicit RNUITextViewComponentDescriptor(
      const ComponentDescriptorParameters& parameters)
      : ConcreteComponentDescriptor<RNUITextViewShadowNode>(parameters),
        textLayoutManager_(getManagerByName<TextLayoutManager>(
            contextContainer_,
            "TextLayoutManager")) {}

 protected:
  void adopt(ShadowNode& shadowNode) const override {
    ConcreteComponentDescriptor<RNUITextViewShadowNode>::adopt(shadowNode);
    static_cast<RNUITextViewShadowNode&>(shadowNode)
        .setTextLayoutManager(textLayoutManager_);
  }

 private:
  const std::shared_ptr<const TextLayoutManager> textLayoutManager_;
};

void RNUITextViewSpec_registerComponentDescriptorsFromCodegen(
  std::shared_ptr<const ComponentDescriptorProviderRegistry> registry);
}
