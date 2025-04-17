echo on 
echo 프로젝트 임시 파일들을 삭제 합니다.!!!
echo  준비가 되었으면 아무키나 누르세요...
pause > Null


Del OctaPadDispenser.ncb
Del OctaPadDispenser.suo
Del Null

cd OctaPadDispenser
Del *.ncb
del *.bak /s
del *.user /s
del *.dmp /s
rmdir /s /q Debug
rmdir /s /q Release
del RCa* /s
del RDa* /s

cd x64
rmdir /s /q Debug
rmdir /s /q Release


cd D:\TOP
cd WATCH_MOLDING
Del *.ilk
Del *.pdb

echo 프로젝트 임시 파일 삭제 완료.!!!