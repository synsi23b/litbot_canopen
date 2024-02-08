from pathlib import Path
import re

def modify_xyz(in_str, factor=10):
    in_str = in_str.split(' ')
    for idx, val in enumerate(in_str):
        in_str[idx] = float(val) * factor
    out_str = '{0} {1} {2}'.format(in_str[0], in_str[1], in_str[2])
    return out_str

def mul_str_10x(instr):
    try:
        return float(instr) * 10.0
    except:
        return instr

match_xyz = re.compile("(.*?)\"(.+?)\s(.+?)\s(.+?)\"(.*)")

def replace_xyz(line):
    mat = match_xyz.match(line)
    if not mat:
        raise ValueError("Not a xyz line??")
    grp = mat.groups()
    return "{}\"{} {} {}\"{}\n".format(*[mul_str_10x(x) for x in grp])


def fix_urdf_scale_re(filepath):
    with open(filepath) as inf:
        lines = inf.readlines()
    outlines = []
    for line in lines:
        if "<origin" in line:
            line = replace_xyz(line)
        line = line.replace('scale="0.001 0.001 0.001"', 'scale="0.01 0.01 0.01"')
        outlines.append(line)
    with open(filepath, "w") as outf:
        outf.writelines(outlines)


if __name__ == '__main__':
    folder = Path(__file__).resolve().parent
    #fix_urdf_scale_re(folder / "litbot_control/rarm.xacro")
    #fix_urdf_scale_re(folder / "litbot_control/larm.xacro")


def fix_urdf_scale(filepath):
    import xml.etree.ElementTree as ET
    #filepath = "litrobotics_description/urdf/litrobotics.xacro"
    file_tree = ET.parse(filepath)
    file_root = file_tree.getroot()

    ## ITS BROKEN

    # for child in file_root.findall("visual"):
    #     print(child.tag, child.attrib)

    # # # modifying the links
    # for link in file_root.iterfind('link'):
    #     # modifying the origin of the inertial
    #     origin = link.find('inertial').find('origin')
    #     xyz = origin.get('xyz')
    #     xyz_new = modify_xyz(xyz)
    #     origin.set('xyz', xyz_new)

    #     # modifying the origin of the visual
    #     origin = link.find('visual').find('origin')
    #     xyz = origin.get('xyz')
    #     xyz_new = modify_xyz(xyz)
    #     origin.set('xyz', xyz_new)

    #     # modifying the origin of the collision
    #     origin = link.find('collision').find('origin')
    #     xyz = origin.get('xyz')
    #     xyz_new = modify_xyz(xyz)
    #     origin.set('xyz', xyz_new)

    #     # modifying the scale of the visual mesh
    #     mesh = link.find('visual').find('geometry').find('mesh')
    #     scale = mesh.get('scale')
    #     scale_new = modify_xyz(scale)
    #     mesh.set('scale', scale_new)

    #     # modifying the scale of the collision mesh
    #     mesh = link.find('collision').find('geometry').find('mesh')
    #     scale = mesh.get('scale')
    #     scale_new = modify_xyz(scale)
    #     mesh.set('scale', scale_new)

    # # # modifying the joints
    # base_joint_thumb = "LHand_LThumb0"
    # base_joint_index = "LHand_LIndex0"
    # base_joint_middle = "LHand_LMiddle0"
    # base_joint_ring = "LHand_LRing0"
    # base_joint_pinky = "LHand_LPinky0"

    # # get upper limits of the base joint for computing the multiplier
    # base_joint_thumb_limit = None
    # base_joint_index_limit = None
    # base_joint_middle_limit = None
    # base_joint_ring_limit = None
    # base_joint_pinky_limit = None

    # for joint in file_root.iterfind('joint'):
    #     joint_name = joint.get('name')

    #     if joint_name[0:6] == "LHand_":
    #         limit = joint.find('limit')

    #         if joint_name.find("LThumb") >= 0:
    #             base_joint_thumb_limit = float(limit.get('upper'))
    #         if joint_name.find("LIndex") >= 0:
    #             base_joint_index_limit = float(limit.get('upper'))
    #         if joint_name.find("LMiddle") >= 0:
    #             base_joint_middle_limit = float(limit.get('upper'))
    #         if joint_name.find("LRing") >= 0:
    #             base_joint_ring_limit = float(limit.get('upper'))
    #         if joint_name.find("LPinky") >= 0:
    #             base_joint_pinky_limit = float(limit.get('upper'))

    # # modify the origin and set the 'mimic' element
    # for joint in file_root.iterfind('joint'):
    #     # modifying the origin
    #     origin = joint.find('origin')
    #     xyz = origin.get('xyz')
    #     xyz_new = modify_xyz(xyz)
    #     origin.set('xyz', xyz_new)

    #     # add the mimic
    #     mimic = xml.etree.ElementTree.Element('mimic')
    #     joint_name = joint.get('name')

    #     if joint_name[0:6] != "LHand_" and joint_name != 'base_joint' and joint_name[0:5] != 'LArm_':
    #         joint.append(mimic)
    #         mimic = joint.find('mimic')

    #         limit = joint.find('limit')
    #         limit_upper = float(limit.get('upper'))

    #         if joint_name.find("LThumb") >= 0:
    #             mimic.set('joint', base_joint_thumb)
    #             mimic.set('multiplier', str(limit_upper / base_joint_thumb_limit))
    #         if joint_name.find("LIndex") >= 0:
    #             mimic.set('joint', base_joint_index)
    #             mimic.set('multiplier', str(limit_upper / base_joint_index_limit))
    #         if joint_name.find("LMiddle") >= 0:
    #             mimic.set('joint', base_joint_middle)
    #             mimic.set('multiplier', str(limit_upper / base_joint_middle_limit))
    #         if joint_name.find("LRing") >= 0:
    #             mimic.set('joint', base_joint_ring)
    #             mimic.set('multiplier', str(limit_upper / base_joint_ring_limit))
    #         if joint_name.find("LPinky") >= 0:
    #             mimic.set('joint', base_joint_pinky)
    #             mimic.set('multiplier', str(limit_upper / base_joint_pinky_limit))

    # file_tree.write(filepath)
    # print("urdf updated successfully")