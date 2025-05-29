import xml.etree.ElementTree
import xml.etree.ElementTree as ET

def modify_xyz(in_str, factor=10):
    in_str = in_str.split(' ')
    for idx, val in enumerate(in_str):
        in_str[idx] = float(val) * factor
    out_str = '{0} {1} {2}'.format(in_str[0], in_str[1], in_str[2])

    return out_str

def parse(filepath):
    file_tree = ET.parse(filepath)
    file_root = file_tree.getroot()

    # modify the links 
    for link in file_root.iterfind('link'):
        # modify the origin of the inertial
        origin = link.find('inertial').find('origin')
        xyz = origin.get('xyz')
        xyz_new = modify_xyz(xyz)
        origin.set('xyz', xyz_new)

        # modify the origin of the visual
        origin = link.find('visual').find('origin')
        xyz = origin.get('xyz')
        xyz_new = modify_xyz(xyz)
        origin.set('xyz', xyz_new)

        # modify the origin of the collision
        origin = link.find('collision').find('origin')
        xyz = origin.get('xyz')
        xyz_new = modify_xyz(xyz)
        origin.set('xyz', xyz_new)

        # modify the scale of the visual mesh
        mesh = link.find('visual').find('geometry').find('mesh')
        scale = mesh.get('scale')
        scale_new = modify_xyz(scale)
        mesh.set('scale', scale_new)

        # modify the scale of the collision mesh
        mesh = link.find('collision').find('geometry').find('mesh')
        scale = mesh.get('scale')
        scale_new = modify_xyz(scale)
        mesh.set('scale', scale_new)

    # modify the joints
    # set the "mimic" attribute for the joints
    for joint in file_root.iterfind('joint'):
        # modifying the origin
        origin = joint.find('origin')
        xyz = origin.get('xyz')
        xyz_new = modify_xyz(xyz)
        origin.set('xyz', xyz_new)

        # set the mimic attribute based on joint names
        joint_name = joint.get('name')

        if joint_name == "l_thumb_mid":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_thumb_bot')
            joint.append(mimic)
        elif joint_name == "l_thumb_top":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_thumb_bot')
            joint.append(mimic)
        elif joint_name == "l_index_mid":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_index_bot')
            joint.append(mimic)
        elif joint_name == "l_index_top":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_index_bot')
            joint.append(mimic)
        elif joint_name == "l_middle_mid":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_middle_bot')
            joint.append(mimic)
        elif joint_name == "l_middle_top":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_middle_bot')
            joint.append(mimic)
        elif joint_name == "l_ring_mid":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_ring_bot')
            joint.append(mimic)
        elif joint_name == "l_ring_top":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_ring_bot')
            joint.append(mimic)
        elif joint_name == "l_pinky_mid":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_pinky_bot')
            joint.append(mimic)
        elif joint_name == "l_pinky_top":
            mimic = xml.etree.ElementTree.Element('mimic')
            mimic.set('joint', 'l_pinky_bot')
            joint.append(mimic)

    file_tree.write(filepath)

def add_header_and_macro(filepath, name):
    with open(filepath, 'r') as file:
        lines = file.readlines()

    del lines[0:5]
    lines.insert(0, "<?xml version=\"1.0\"?>\n")
    lines.insert(1, "<robot name=\"LeftForearm\" xmlns:xacro=\"http://www.ros.org/wiki/xacro\">\n")
    lines.insert(2, "\n<xacro:macro name=\"{}\" params=\"parent *origin\">\n\n".format(name))
    lines.insert(len(lines)-2, "\n</xacro:macro>")

    with open(filepath, 'w') as file:
        file.writelines(lines)
    

if __name__ == '__main__':
    filepath = "LeftForearm_description/urdf/LeftForearm.xacro"
    parse(filepath)
    add_header_and_macro(filepath, "left_forearm_macro")
    print("URDF successfully parsed")

    # please manually add for now:
    # <joint name="base_link_joint" type="fixed">
    #     <xacro:insert_block name="origin" />
    #     <parent link="${parent}"/>
    #     <child link="base_link"/>
    # </joint>

    # litbot_mock_urdf.xacro am besten auch noch den ros2_controll teil automatisch mit anpassen
    # ggf. in files aufteilen und die hinzufügen

    # generell ein bisschen verallgemeinern
    # Namen etc. z.b. als array übergeben was gemimict werden soll