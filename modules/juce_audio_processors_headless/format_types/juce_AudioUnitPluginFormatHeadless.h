/*
  ==============================================================================

   This file is part of the JUCE framework.
   Copyright (c) Raw Material Software Limited

   JUCE is an open source framework subject to commercial or open source
   licensing.

   By downloading, installing, or using the JUCE framework, or combining the
   JUCE framework with any other source code, object code, content or any other
   copyrightable work, you agree to the terms of the JUCE End User Licence
   Agreement, and all incorporated terms including the JUCE Privacy Policy and
   the JUCE Website Terms of Service, as applicable, which will bind you. If you
   do not agree to the terms of these agreements, we will not license the JUCE
   framework to you, and you must discontinue the installation or download
   process and cease use of the JUCE framework.

   JUCE End User Licence Agreement: https://juce.com/legal/juce-9-licence/
   JUCE Privacy Policy: https://juce.com/juce-privacy-policy
   JUCE Website Terms of Service: https://juce.com/juce-website-terms-of-service/

   Or:

   You may also use this code under the terms of the AGPLv3:
   https://www.gnu.org/licenses/agpl-3.0.en.html

   THE JUCE FRAMEWORK IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL
   WARRANTIES, WHETHER EXPRESSED OR IMPLIED, INCLUDING WARRANTY OF
   MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE, ARE DISCLAIMED.

  ==============================================================================
*/

namespace juce
{

#if JUCE_INTERNAL_HAS_AU || DOXYGEN

//==============================================================================
/**
    Implements a plugin format manager for AudioUnits.

    @tags{Audio}
*/
class JUCE_API  AudioUnitPluginFormatHeadless   : public AudioPluginFormat
{
public:
    //==============================================================================
    AudioUnitPluginFormatHeadless() = default;

    //==============================================================================
    /** Chooses which plug-ins are loaded into a separate process.

        AUv3 plug-ins always run in the system's hosting service. AUv2 plug-ins are
        loaded into the host process by default. A sandboxed host can only do that for
        AUv2 plug-ins that carry the sandbox-safe flag; the OS refuses every other one
        (AudioComponentInstanceNew fails with -3000). Loading those out of process, as
        Logic does, makes them usable from a sandboxed host at the cost of an
        inter-process call per render block.

        A plug-in that is loaded out of process is created asynchronously:
        requiresUnblockedMessageThreadDuringCreation() returns true for it, and the
        message thread must be free to run while it is created.
    */
    enum class ProcessIsolation
    {
        inProcess,            /**< AUv2 plug-ins are loaded into this process. */
        whenSandboxRequires,  /**< AUv2 plug-ins without the sandbox-safe flag are loaded out of process
                                   if this process is sandboxed; all others into this process. */
        outOfProcess          /**< Every plug-in is loaded out of process. */
    };

    /** Sets where AUv2 plug-ins are loaded. Affects plug-ins created after the call. */
    void setProcessIsolation (ProcessIsolation newIsolation) noexcept   { isolation = newIsolation; }

    /** Returns where AUv2 plug-ins are loaded. */
    ProcessIsolation getProcessIsolation() const noexcept               { return isolation; }

    //==============================================================================
    static String getFormatName()                   { return "AudioUnit"; }
    String getName() const override                 { return getFormatName(); }
    bool canScanForPlugins() const override         { return true; }
    bool isTrivialToScan() const override           { return false; }

    void findAllTypesForFile (OwnedArray<PluginDescription>&, const String& fileOrIdentifier) override;
    bool fileMightContainThisPluginType (const String& fileOrIdentifier) override;
    String getNameOfPluginFromIdentifier (const String& fileOrIdentifier) override;
    bool pluginNeedsRescanning (const PluginDescription&) override;
    StringArray searchPathsForPlugins (const FileSearchPath&, bool recursive, bool) override;
    bool doesPluginStillExist (const PluginDescription&) override;
    FileSearchPath getDefaultLocationsToSearch() override;
    void createARAFactoryAsync (const PluginDescription&, ARAFactoryCreationCallback callback) override;

private:
    //==============================================================================
    void createPluginInstance (const PluginDescription&, double initialSampleRate,
                               int initialBufferSize, PluginCreationCallback) override;
    bool requiresUnblockedMessageThreadDuringCreation (const PluginDescription&) const override;

    ProcessIsolation isolation = ProcessIsolation::inProcess;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioUnitPluginFormatHeadless)
};

#endif

}
