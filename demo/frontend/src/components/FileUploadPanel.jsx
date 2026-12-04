import React, { useState, useRef } from 'react';
import { Upload, FileText, Check, AlertCircle, Download } from 'lucide-react';

export default function FileUploadPanel({ onUpload, loading }) {
  const [dragOver, setDragOver] = useState(false);
  const [selectedFile, setSelectedFile] = useState(null);
  const fileInputRef = useRef(null);

  const handleDragOver = (e) => {
    e.preventDefault();
    setDragOver(true);
  };

  const handleDragLeave = () => {
    setDragOver(false);
  };

  const handleDrop = (e) => {
    e.preventDefault();
    setDragOver(false);
    if (e.dataTransfer.files && e.dataTransfer.files.length > 0) {
      handleFileSelected(e.dataTransfer.files[0]);
    }
  };

  const handleFileChange = (e) => {
    if (e.target.files && e.target.files.length > 0) {
      handleFileSelected(e.target.files[0]);
    }
  };

  const handleFileSelected = (file) => {
    const ext = file.name.split('.').pop().toLowerCase();
    if (ext !== 'csv' && ext !== 'json') {
      alert('Only CSV and JSON files are supported.');
      return;
    }
    setSelectedFile(file);
  };

  const handleUploadSubmit = () => {
    if (selectedFile) {
      onUpload(selectedFile);
    }
  };

  // Sample data generators for jury demonstration
  const downloadSampleCsv = () => {
    const csvContent = 
      "transaction_id,amount,usual_amount,transactions_last_hour,new_recipient\n" +
      "TX-1001,24000,2000,8,true\n" +
      "TX-1002,1500,1000,2,false\n" +
      "TX-1003,50000,5000,7,true\n" +
      "TX-1004,3000,3000,1,false\n" +
      "TX-1005,95000,4000,9,true\n" +
      "TX-1006,12000,1000,10,true\n";
    downloadFile(csvContent, "lasc_sample_transactions.csv", "text/csv");
  };

  const downloadEdgeCaseCsv = () => {
    const csvContent = 
      "transaction_id,amount,usual_amount,transactions_last_hour,new_recipient\n" +
      "TX-VALID-1,24000,2000,8,true\n" +
      "TX-ERR-USUAL-ZERO,1500,0,2,false\n" + // will be rejected (usual_amount <= 0)
      "TX-VALID-2,10000,1000,3,false\n" +
      "TX-ERR-NEG-AMOUNT,-500,1000,1,false\n" + // will be rejected (negative amount)
      "TX-VALID-3,45000,3000,6,true\n";
    downloadFile(csvContent, "lasc_validation_test_cases.csv", "text/csv");
  };

  const downloadSampleJson = () => {
    const jsonContent = JSON.stringify({
      transactions: [
        { transaction_id: "TX-J101", amount: 24000, usual_amount: 2000, transactions_last_hour: 8, new_recipient: true },
        { transaction_id: "TX-J102", amount: 1500, usual_amount: 1000, transactions_last_hour: 2, new_recipient: false },
        { transaction_id: "TX-J103", amount: 35000, usual_amount: 3500, transactions_last_hour: 5, new_recipient: true }
      ]
    }, null, 2);
    downloadFile(jsonContent, "lasc_sample_transactions.json", "application/json");
  };

  const downloadFile = (content, filename, type) => {
    const blob = new Blob([content], { type });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = filename;
    a.click();
    URL.revokeObjectURL(url);
  };

  return (
    <div className="card" style={{ marginBottom: '24px' }}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '16px', flexWrap: 'wrap', gap: '12px' }}>
        <div>
          <h3 className="title-md">BATCH DATASET INGESTION</h3>
          <p className="body-sm" style={{ color: 'var(--muted)' }}>
            Upload synthetic bank transaction files in standard CSV or JSON format for bulk multi-party evaluation.
          </p>
        </div>

        {/* Sample Download Buttons */}
        <div style={{ display: 'flex', gap: '8px', flexWrap: 'wrap' }}>
          <button 
            type="button" 
            onClick={downloadSampleCsv}
            className="btn btn-secondary" 
            style={{ height: '34px', padding: '4px 12px', fontSize: '11px' }}
          >
            <Download size={14} /> Download Sample CSV
          </button>
          <button 
            type="button" 
            onClick={downloadEdgeCaseCsv}
            className="btn btn-secondary" 
            style={{ height: '34px', padding: '4px 12px', fontSize: '11px' }}
          >
            <Download size={14} /> Edge Cases (Validation Test)
          </button>
          <button 
            type="button" 
            onClick={downloadSampleJson}
            className="btn btn-secondary" 
            style={{ height: '34px', padding: '4px 12px', fontSize: '11px' }}
          >
            <Download size={14} /> Sample JSON
          </button>
        </div>
      </div>

      {/* Drag & Drop Area */}
      <div
        onDragOver={handleDragOver}
        onDragLeave={handleDragLeave}
        onDrop={handleDrop}
        onClick={() => fileInputRef.current && fileInputRef.current.click()}
        style={{
          border: dragOver ? '2px dashed var(--signal-orange-light)' : '2px dashed var(--hairline-strong)',
          borderRadius: '24px',
          backgroundColor: dragOver ? 'rgba(243, 115, 56, 0.06)' : 'var(--canvas)',
          padding: '48px 24px',
          textAlign: 'center',
          cursor: 'pointer',
          marginBottom: '20px',
          transition: 'all 0.15s ease'
        }}
      >
        <input 
          ref={fileInputRef}
          type="file" 
          accept=".csv,.json,text/csv,application/json" 
          style={{ display: 'none' }}
          onChange={handleFileChange}
        />
        <Upload size={36} color="var(--primary)" style={{ margin: '0 auto 16px' }} />
        <h4 className="title-sm" style={{ marginBottom: '8px' }}>
          {selectedFile ? selectedFile.name : 'Select or drag synthetic transaction CSV / JSON here'}
        </h4>
        <p className="caption">
          {selectedFile 
            ? `${(selectedFile.size / 1024).toFixed(1)} KB • Ready for authoritative backend validation`
            : 'Max file limit: 10 MB • Supports UTF-8 CSV with header or JSON arrays'}
        </p>
      </div>

      <div style={{ display: 'flex', justifyContent: 'flex-end', gap: '16px' }}>
        <button
          onClick={handleUploadSubmit}
          disabled={!selectedFile || loading}
          className="btn btn-primary"
        >
          {loading ? 'Validating on C++ Backend...' : 'Validate & Ingest Dataset'}
        </button>
      </div>
    </div>
  );
}
