#!/bin/sh
#EmicallDocumentsLocalPath, the hard-code document path, so don't modify it.
FXDEV_BASE_PATH=/usr/local/FxDev
FXDEV_DocumentsLocalPath=$FXDEV_BASE_PATH/documents

#EmicallDocumentPath,the real path of documents, can be changed according to server environment.
FxDevDocumentPath=$FXDEV_BASE_PATH/documents
if [ ! -d $FxDevDocumentPath ]; then
	install -c -d $FxDevDocumentPath
	chmod 0777 $FxDevDocumentPath
	chown www-data:www-data $FxDevDocumentPath
fi
# If nfs is used, mount nfs server here.

if [ "$FxDevDocumentPath" != "$FxDevDocumentsLocalPath" ]; then
	# the read path is not hard-code path, a link is created.
	cd $FXDEV_BASE_PATH/
	if [ -f documents ]; then
		rm -f documents
		ln -sf $FxDevDocumentPath documents
	elif [ -d documents ]; then
		echo "###### ${FxDevDocumentsLocalPath} is existed, please check if it is right !! ######"
	elif [ -L documents ]; then
		rm -f documents
		ln -sf $FxDevDocumentPath documents
	elif [ ! -e documents ]; then
		ln -sf $FxDevDocumentPath documents
	else
		echo "###### ${FxDevDocumentsLocalPath} is not a regular file, directory or link !! ######"
	fi
	cd -
fi
