import xml.etree.ElementTree as ET

from ur5_grasp.model_factory import duplo_sdf, hammer_sdf, table_sdf


def test_generated_sdf_is_well_formed():
    documents = [
        table_sdf('table', (1.0, 0.8, 0.06), (0.3, 0.3, 0.3, 1.0)),
        duplo_sdf('duplo', (0.0631, 0.031, 0.0231), 0.018, (1.0, 0.0, 0.0, 1.0)),
        hammer_sdf('hammer', 0.262, 0.026, 0.081, 0.030, 0.040, 0.45),
    ]
    for document in documents:
        assert ET.fromstring(document).tag == 'sdf'



def test_hammer_disables_gravity_on_its_link():
    root = ET.fromstring(
        hammer_sdf('hammer', 0.262, 0.026, 0.081, 0.030, 0.040, 0.45)
    )
    assert root.findtext('./model/link/gravity') == 'false'
    assert root.find('./model/gravity') is None
