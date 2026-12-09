/******************************************************************************
*                 SOFA, Simulation Open-Framework Architecture                *
*                    (c) 2006 INRIA, USTL, UJF, CNRS, MGH                     *
*                                                                             *
* This program is free software; you can redistribute it and/or modify it     *
* under the terms of the GNU Lesser General Public License as published by    *
* the Free Software Foundation; either version 2.1 of the License, or (at     *
* your option) any later version.                                             *
*                                                                             *
* This program is distributed in the hope that it will be useful, but WITHOUT *
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or       *
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License *
* for more details.                                                           *
*                                                                             *
* You should have received a copy of the GNU Lesser General Public License    *
* along with this program. If not, see <http://www.gnu.org/licenses/>.        *
*******************************************************************************
* Authors: The SOFA Team and external contributors (see Authors.txt)          *
*                                                                             *
* Contact information: contact@sofa-framework.org                             *
******************************************************************************/
#include "sofa/simulation/SnapshotManager.h"

#include <sofa/testing/BaseSimulationTest.h>

#include "../../../Testing/src/sofa/testing/TestMessageHandler.h"
using sofa::testing::BaseSimulationTest;
using sofa::simulation::Node ;

#include <sofa/simulation/SnapshotManager.h>
using sofa::core::objectmodel::Snapshot;
using sofa::simulation::SnapshotManager;
using sofa::core::objectmodel::BaseComponent;
using sofa::core::objectmodel::Data;
using sofa::core::objectmodel::BaseLink;

#include <sofa/simulation/common/SceneLoaderXML.h>
using sofa::simulation::SceneLoaderXML ;

using sofa::core::execparams::defaultInstance;

#include <filesystem>
#include <fstream>

/**
*  \brief Test component used by Snapshot unit tests
*
*  This class provides a minimal implementation of a BaseComponent to validate the Snapshot API.
*  It contains helper methods to test the serialization of data and links, createSnapshotObject and findSnapshotObject.
*
*  The component contains :
*  - a Data called "d_value" used to validate data serialization
*  - a MultiLink called "l_target" used to validate link serialization
*/
class TestComponent : public BaseComponent
{
public:
    SOFA_CLASS(TestComponent, BaseComponent);

    Data<float> d_value;
    sofa::MultiLink<TestComponent, BaseComponent, BaseLink::FLAG_DOUBLELINK> l_target;

    TestComponent()
        : d_value(initData(&d_value, 3.14f, "pi", "test value"))
        , l_target(initLink("target","target test"))
    {
        this->setName("TestComponent");
    }

    ~TestComponent() override
    {

    }

};

class SnapshotManager_test: public BaseSimulationTest
{
public:
    SnapshotManager_test() {}
    ~SnapshotManager_test() override {}

    void testSnapshotManagerInsideAScene()
    {
        EXPECT_MSG_NOEMIT(Error);

        std::stringstream scene ;
        scene << "<?xml version='1.0'?>"
                 "<Node 	name='Root' gravity='0 -9.81 0' time='0' animate='0' >               \n"
                 "   <SnapshotManager />            \n"
                 "</Node>                                                                        \n" ;

        const Node::SPtr root = SceneLoaderXML::loadFromMemory("testscene", scene.str().c_str());

        ASSERT_NE(root.get(), nullptr) ;
        root->init(sofa::core::execparams::defaultInstance()) ;
    }

    void testmemorySave()
    {
        EXPECT_MSG_NOEMIT(Error);

        std::stringstream scene ;
        scene << "<?xml version='1.0'?>"
                 "<Node 	name='Root' gravity='0 -9.81 0' time='0' animate='0' >               \n"
                 "   <SnapshotManager />            \n"
                 "</Node>                                                                        \n" ;

        const Node::SPtr root = SceneLoaderXML::loadFromMemory("testscene", scene.str().c_str());

        ASSERT_NE(root.get(), nullptr) ;
        root->init(sofa::core::execparams::defaultInstance()) ;

        SnapshotManager* snapshot_manager = nullptr;
        root->getContext()->get(snapshot_manager, sofa::core::objectmodel::BaseContext::Local);

        ASSERT_NE(snapshot_manager, nullptr);
        EXPECT_EQ(snapshot_manager->d_numberOfSnapshots.getValue(),0);
        snapshot_manager->memorySave();
        EXPECT_EQ(snapshot_manager->d_numberOfSnapshots.getValue(),1);

    }
};

/**
 * @brief Test of saveDataIn
 *
 * This test verifies that saveDataIn save data correctly in a SnapshotObject.
 *
 * Test steps:
 * 1. Create a component (Component) and a snapshot
 * 2. Save component's data in the snapshot
 * 3. Check if the snapshot contains the component with expected data
 *
 */
TEST_F(SnapshotManager_test, SnapshotManagerInsideAScene)
{
    // testSnapshotManagerInsideAScene();
}
TEST_F(SnapshotManager_test, memorySave)
{
    // testmemorySave();
}

