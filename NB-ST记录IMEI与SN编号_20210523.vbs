#$language = "VBScript"
#$interface = "1.0"

Dim objShell
Dim objExcel
Set objShell = CreateObject("WScript.Shell")
Set objFSO = CreateObject("Scripting.FileSystemObject")
Set objExcel = CreateObject( "Excel.Application" ) 

crt.Screen.Synchronous = True
strFileName = "C:\Users\playmaker\Desktop\NB-ST 生产标签.xlsx"

NB_ST = "NC35"
Test_year = "L"
Test_week = 19
coding = 1
DIM test_status

Sub Main
	Dim LastX
	LastX=2
	
	if objFSO.fileExists(strFileName) Then	
		'文件存在，接着上次数据继续记录
		objExcel.WorkBooks.Open( strFileName )
		objExcel.WorkSheets(1).Activate	
		LastX = objExcel.ActiveSheet.UsedRange.Rows.Count + 1
		coding = LastX -1
	else
		'文件不存在，创建EXCEL文件并配置
		Set objWorkbook = objExcel.Workbooks.Add()
		objWorkbook.SaveAs(strFileName)
		set objWorkbook = nothing
		objExcel.WorkBooks.Open( strFileName )
		objExcel.Visible = false
		objExcel.WorkSheets(1).Activate	
		objExcel.ActiveSheet.Rows.Font.Bold = True 
		objExcel.Cells(1,1).Value = "IMEI"
		objExcel.Cells(1,4).Value = "SN"
		objExcel.Range("A:F").HorizontalAlignment = 3 '居中
		objExcel.Columns("A:F").ColumnWidth = 20      '指定从A列至F列的列宽
		objExcel.Range("A:F").NumberFormatLocal = "@" '文本模式                  
	end if
		
	do	
		msgbox "开始测试"
			
		crt.sleep 2000
		
		'检测IO状态
		if msgbox("指示灯是否正常？",vbYesNo) = vbYes Then
			test_status = True
		else 
			test_status = false
		End if
		
		'记录SN
		If test_status then	
			crt.sleep 1000
			crt.Screen.Send "AT+CGSN=1" & VbCr			
			crt.Screen.WaitForString("+CGSN:") 
			IMEI = crt.Screen.ReadString("OK")
			IMEI = right(IMEI, len(IMEI)-Instr(IMEI, "\n"))
			
			objExcel.Cells(LastX,1).Value = replace(IMEI,vbCrLf," ") 
			objExcel.Cells(LastX,4).Value = NB_ST & Test_year & Test_week & right("000"&coding,4)		
		End If
		
		'检测SIM卡
		If test_status then
			crt.sleep 1000
			crt.Screen.Send "AT+CIMI" & VbCr
			If crt.screen.WaitForString("460", 4) <> True Then
				MsgBox "SIM 卡检测失败,是否接入了SIM卡?"
				test_status = false
			End If
		End If
		
		' 信号强度检查. 
		If test_status then	
			do
				crt.sleep 2000
				csq_state = true
				crt.Screen.Send "AT+CSQ" & VbCr		
				crt.Screen.WaitForString("+CSQ:") 
				CSQ = crt.Screen.ReadString(",")		
				CSQ = formatnumber(CSQ,2,true)
				If result_CSQ = false and retry < 10 then
					If CSQ >31 or CSQ=0  then
						result_CSQ = false
						csq_state = false
						retry = retry + 1
					Else
						result_CSQ = true
						csq_state = true
						retry=101
					End If
				End If
				
				If csq_state then 
					exit do				
				End If
				crt.screen.WaitForString("OK")
			loop
			If result_CSQ=false then 
				msgbox "入网检测失败"		
			End If
		End If
		
		
					
		
		if msgbox("测试结束？",vbYesNo) = vbYes Then
			exit do
		else
			LastX=LastX+1
			coding=coding+1
		end if
	loop	
	objExcel.Quit

End Sub
