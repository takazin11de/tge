"""Build the dependency-free TGE C extension with Python's standard library."""
from pathlib import Path
import json,sys,zipfile
from xml.etree import ElementTree as ET

base=Path(__file__).resolve().parents[1]/'editors'/'vscode'
info=json.loads((base/'package.json').read_text(encoding='utf-8'))
version=info['version']
dest=Path(sys.argv[1] if len(sys.argv)>1 else base.parents[1]/'tge-c.vsix')
manifest=f'''<?xml version="1.0" encoding="utf-8"?>
<PackageManifest Version="2.0.0" xmlns="http://schemas.microsoft.com/developer/vsx-schema/2011" xmlns:d="http://schemas.microsoft.com/developer/vsx-schema-design/2011">
 <Metadata>
  <Identity Language="en-US" Id="{info['name']}" Version="{version}" Publisher="{info['publisher']}"/>
  <DisplayName>TGE C</DisplayName>
  <Description xml:space="preserve">{info['description']}</Description>
  <License>extension/LICENSE.txt</License>
  <Categories>Programming Languages,Formatters</Categories>
  <GalleryFlags>Public</GalleryFlags>
  <Properties>
   <Property Id="Microsoft.VisualStudio.Code.Engine" Value="{info['engines']['vscode']}"/>
   <Property Id="Microsoft.VisualStudio.Code.ExtensionKind" Value="workspace"/>
   <Property Id="Microsoft.VisualStudio.Code.ExecutesCode" Value="true"/>
  </Properties>
 </Metadata>
 <Installation><InstallationTarget Id="Microsoft.VisualStudio.Code"/></Installation>
 <Dependencies/>
 <Assets>
  <Asset Type="Microsoft.VisualStudio.Services.Content.License" Path="extension/LICENSE.txt" Addressable="true"/>
  <Asset Type="Microsoft.VisualStudio.Code.Manifest" Path="extension/package.json" Addressable="true"/>
  <Asset Type="Microsoft.VisualStudio.Services.Content.Details" Path="extension/README.md" Addressable="true"/>
 </Assets>
</PackageManifest>'''
types='''<?xml version="1.0" encoding="utf-8"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
 <Default Extension="json" ContentType="application/json"/>
 <Default Extension="js" ContentType="application/javascript"/>
 <Default Extension="md" ContentType="text/markdown"/>
 <Default Extension="txt" ContentType="text/plain"/>
 <Default Extension="vsixmanifest" ContentType="text/xml"/>
</Types>'''
ET.fromstring(manifest)
ET.fromstring(types)
with zipfile.ZipFile(dest,'w',zipfile.ZIP_DEFLATED) as z:
    z.writestr('extension.vsixmanifest',manifest)
    z.writestr('[Content_Types].xml',types)
    z.write(base.parents[1]/"LICENSE","extension/LICENSE.txt")
    for name in ('package.json','extension.js','README.md'):
        z.write(base/name,'extension/'+name)
with zipfile.ZipFile(dest) as z:
    assert z.testzip() is None
print(dest)
